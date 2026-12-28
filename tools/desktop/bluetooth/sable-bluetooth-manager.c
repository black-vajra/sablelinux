#include <gtk/gtk.h>
#include <gio/gio.h>
#include <stdlib.h>
#include <string.h>

#define BLUEZ "org.bluez"
#define ADAPTER "org.bluez.Adapter1"
#define DEVICE "org.bluez.Device1"
#define AGENT_PATH "/org/sablelinux/BluetoothAgent"

enum {
    NAME, ADDRESS, STATE, PATH,
    PAIRED, TRUSTED, CONNECTED, NCOLS
};

static GDBusConnection *bus;
static GtkWidget *window, *summary, *message;
static GtkWidget *power_btn, *scan_btn, *pair_btn;
static GtkWidget *connect_btn, *trust_btn, *forget_btn;
static GtkWidget *volume, *output_btn;
static GtkWidget *agent_dialog;
static GtkListStore *store;
static GtkTreeSelection *selection;
static gchar *adapter_path, *audio_sink;
static gboolean powered, scanning, busy, refreshing, agent_ready;
static guint refresh_timer, volume_timer;
static gchar *pending_sink;
static gint pending_volume;

typedef struct {
    gchar *path, *name, *address;
    gboolean paired, trusted, connected;
} Selected;

static void refresh(void);

static void clear_selected(Selected *d)
{
    g_free(d->path);
    g_free(d->name);
    g_free(d->address);
}

static gboolean selected(Selected *d)
{
    GtkTreeModel *model;
    GtkTreeIter iter;

    memset(d, 0, sizeof(*d));

    if (!gtk_tree_selection_get_selected(selection, &model, &iter))
        return FALSE;

    gtk_tree_model_get(model, &iter,
        PATH, &d->path, NAME, &d->name,
        ADDRESS, &d->address,
        PAIRED, &d->paired, TRUSTED, &d->trusted,
        CONNECTED, &d->connected, -1);

    return TRUE;
}

static void status(const gchar *text)
{
    if (window)
        gtk_label_set_text(GTK_LABEL(message), text);
}

static GVariant *objects(GDBusConnection *connection)
{
    GError *error = NULL;

    GVariant *reply = g_dbus_connection_call_sync(
        connection, BLUEZ, "/",
        "org.freedesktop.DBus.ObjectManager",
        "GetManagedObjects", NULL,
        G_VARIANT_TYPE("(a{oa{sa{sv}}})"),
        G_DBUS_CALL_FLAGS_NONE, 2500, NULL, &error);

    if (!reply) {
        g_clear_error(&error);
        return NULL;
    }

    GVariant *result = g_variant_get_child_value(reply, 0);
    g_variant_unref(reply);
    return result;
}

static gboolean boolean(GVariant *props, const gchar *key)
{
    gboolean value = FALSE;
    g_variant_lookup(props, key, "b", &value);
    return value;
}

static gchar *pactl(gchar **argv)
{
    gchar *out = NULL;
    gint result = 0;

    if (!g_spawn_sync(NULL, argv, NULL,
            G_SPAWN_SEARCH_PATH | G_SPAWN_STDERR_TO_DEV_NULL,
            NULL, NULL, &out, NULL, &result, NULL)
        || !g_spawn_check_wait_status(result, NULL)) {
        g_free(out);
        return NULL;
    }

    return out;
}

static gchar *find_audio_sink(const gchar *address)
{
    gchar *mac = g_strdup(address);
    for (gchar *p = mac; *p; p++)
        if (*p == ':') *p = '_';

    gchar *prefix = g_strdup_printf("bluez_output.%s.", mac);
    gchar *argv[] = {"pactl", "list", "short", "sinks", NULL};
    gchar *out = pactl(argv);
    gchar *result = NULL;

    if (out) {
        gchar **lines = g_strsplit(out, "\n", -1);

        for (gint i = 0; lines[i]; i++) {
            gchar **fields = g_strsplit(lines[i], "\t", -1);

            if (fields[0] && fields[1]
                && g_str_has_prefix(fields[1], prefix)) {
                result = g_strdup(fields[1]);
                g_strfreev(fields);
                break;
            }

            g_strfreev(fields);
        }

        g_strfreev(lines);
    }

    g_free(out);
    g_free(prefix);
    g_free(mac);
    return result;
}

static void update_controls(void)
{
    if (refreshing || !window) return;

    Selected d;
    gboolean have = selected(&d);
    gboolean available = adapter_path != NULL && !busy;

    gtk_button_set_label(GTK_BUTTON(power_btn),
        powered ? "Turn off" : "Turn on");

    gtk_button_set_label(GTK_BUTTON(scan_btn),
        scanning ? "Stop scan" : "Scan");

    gtk_button_set_label(GTK_BUTTON(connect_btn),
        have && d.connected ? "Disconnect" : "Connect");

    gtk_button_set_label(GTK_BUTTON(trust_btn),
        have && d.trusted ? "Untrust" : "Trust");

    gtk_widget_set_sensitive(power_btn, available);
    gtk_widget_set_sensitive(scan_btn, available && powered);
    gtk_widget_set_sensitive(pair_btn,
        available && powered && have && !d.paired && agent_ready);
    gtk_widget_set_sensitive(connect_btn,
        available && powered && have && d.paired);
    gtk_widget_set_sensitive(trust_btn,
        available && have && d.paired);
    gtk_widget_set_sensitive(forget_btn,
        available && have && d.paired);

    g_clear_pointer(&audio_sink, g_free);

    if (have && d.connected)
        audio_sink = find_audio_sink(d.address);

    gtk_widget_set_sensitive(volume, audio_sink != NULL);
    gtk_widget_set_sensitive(output_btn, audio_sink != NULL);

    if (audio_sink && !volume_timer) {
        gchar *argv[] = {"pactl", "get-sink-volume", audio_sink, NULL};
        gchar *out = pactl(argv);

        if (out) {
            gchar *end = strchr(out, '%');

            if (end) {
                gchar *start = end;
                while (start > out && g_ascii_isdigit(start[-1]))
                    start--;

                if (start != end) {
                    refreshing = TRUE;
                    gtk_range_set_value(GTK_RANGE(volume),
                        CLAMP(atoi(start), 0, 100));
                    refreshing = FALSE;
                }
            }
        }

        g_free(out);
    }

    if (have) clear_selected(&d);
}

static void refresh(void)
{
    if (!window || !bus) return;

    Selected previous;
    gboolean had_selection = selected(&previous);
    GVariant *managed = objects(bus);

    if (!managed) {
        gtk_label_set_text(GTK_LABEL(summary), "BlueZ unavailable");
        g_clear_pointer(&adapter_path, g_free);
        powered = FALSE;
        update_controls();
        if (had_selection) clear_selected(&previous);
        return;
    }

    refreshing = TRUE;

    g_clear_pointer(&adapter_path, g_free);
    powered = FALSE;

    GVariantIter iter;
    const gchar *path;
    GVariant *interfaces;

    g_variant_iter_init(&iter, managed);

    while (g_variant_iter_next(&iter, "{&o@a{sa{sv}}}",
                               &path, &interfaces)) {
        GVariant *props = g_variant_lookup_value(
            interfaces, ADAPTER, G_VARIANT_TYPE("a{sv}"));

        if (props && !adapter_path) {
            adapter_path = g_strdup(path);
            powered = boolean(props, "Powered");
        }

        if (props) g_variant_unref(props);
        g_variant_unref(interfaces);
    }

    if (!powered) scanning = FALSE;

    gtk_list_store_clear(store);

    gint count = 0, connected_count = 0;
    GtkTreeIter restored;
    gboolean restore_selection = FALSE;

    g_variant_iter_init(&iter, managed);

    while (g_variant_iter_next(&iter, "{&o@a{sa{sv}}}",
                               &path, &interfaces)) {

        GVariant *props = g_variant_lookup_value(
            interfaces, DEVICE, G_VARIANT_TYPE("a{sv}"));

        if (props) {
            const gchar *parent = NULL;
            const gchar *name = NULL;
            const gchar *address = NULL;

            g_variant_lookup(props, "Adapter", "&o", &parent);
            g_variant_lookup(props, "Alias", "&s", &name);
            g_variant_lookup(props, "Address", "&s", &address);

            if (adapter_path && parent && address
                && g_str_equal(parent, adapter_path)) {

                gboolean paired = boolean(props, "Paired");
                gboolean trusted = boolean(props, "Trusted");
                gboolean connected = boolean(props, "Connected");

                GtkTreeIter row;
                gtk_list_store_append(store, &row);

                gtk_list_store_set(store, &row,
                    NAME, name ? name : address,
                    ADDRESS, address,
                    STATE, connected ? "Connected" :
                        paired ? "Paired" : "Discovered",
                    PATH, path,
                    PAIRED, paired,
                    TRUSTED, trusted,
                    CONNECTED, connected, -1);

                count++;
                if (connected) connected_count++;

                if (had_selection && g_str_equal(previous.path, path)) {
                    restored = row;
                    restore_selection = TRUE;
                }
            }

            g_variant_unref(props);
        }

        g_variant_unref(interfaces);
    }

    g_variant_unref(managed);

    if (restore_selection)
        gtk_tree_selection_select_iter(selection, &restored);

    gchar *text = adapter_path
        ? g_strdup_printf("Bluetooth %s  |  %d devices  |  %d connected",
            powered ? "on" : "off", count, connected_count)
        : g_strdup("No Bluetooth adapter");

    gtk_label_set_text(GTK_LABEL(summary), text);
    g_free(text);

    if (had_selection) clear_selected(&previous);

    refreshing = FALSE;
    update_controls();
}

static gboolean refresh_tick(gpointer data)
{
    (void)data;
    if (!busy) refresh();
    return G_SOURCE_CONTINUE;
}

static void operation_done(GObject *source, GAsyncResult *result,
                           gpointer data)
{
    GError *error = NULL;
    GVariant *reply = g_dbus_connection_call_finish(
        G_DBUS_CONNECTION(source), result, &error);

    gint scan_change = GPOINTER_TO_INT(data);

    busy = FALSE;

    if (error) {
        g_dbus_error_strip_remote_error(error);
        status(error->message);
        g_error_free(error);
    } else {
        if (scan_change) scanning = scan_change > 0;
        status("Operation completed");
    }

    if (reply) g_variant_unref(reply);

    if (window) refresh();
}

static void operation(const gchar *path, const gchar *interface,
                      const gchar *method, GVariant *args,
                      const gchar *label, gint scan_change)
{
    if (!path || busy) return;

    busy = TRUE;
    status(label);
    update_controls();

    g_dbus_connection_call(bus, BLUEZ, path,
        interface, method, args, NULL,
        G_DBUS_CALL_FLAGS_NONE, 60000, NULL,
        operation_done, GINT_TO_POINTER(scan_change));
}

static gboolean confirm(const gchar *text)
{
    if (!window) return FALSE;

    GtkWidget *dialog = gtk_message_dialog_new(
        GTK_WINDOW(window), GTK_DIALOG_MODAL,
        GTK_MESSAGE_QUESTION, GTK_BUTTONS_YES_NO,
        "%s", text);

    agent_dialog = dialog;
    gint response = gtk_dialog_run(GTK_DIALOG(dialog));
    agent_dialog = NULL;
    gtk_widget_destroy(dialog);

    return response == GTK_RESPONSE_YES;
}

static gchar *request_input(const gchar *title)
{
    if (!window) return NULL;

    GtkWidget *dialog = gtk_dialog_new_with_buttons(
        title, GTK_WINDOW(window), GTK_DIALOG_MODAL,
        "Cancel", GTK_RESPONSE_CANCEL,
        "Confirm", GTK_RESPONSE_OK, NULL);

    GtkWidget *entry = gtk_entry_new();

    gtk_entry_set_activates_default(GTK_ENTRY(entry), TRUE);
    gtk_dialog_set_default_response(GTK_DIALOG(dialog), GTK_RESPONSE_OK);

    gtk_container_set_border_width(GTK_CONTAINER(dialog), 12);
    gtk_box_pack_start(GTK_BOX(gtk_dialog_get_content_area(
        GTK_DIALOG(dialog))), entry, TRUE, TRUE, 8);

    gtk_widget_show_all(dialog);

    agent_dialog = dialog;
    gint response = gtk_dialog_run(GTK_DIALOG(dialog));
    agent_dialog = NULL;

    gchar *value = response == GTK_RESPONSE_OK
        ? g_strdup(gtk_entry_get_text(GTK_ENTRY(entry))) : NULL;

    gtk_widget_destroy(dialog);
    return value;
}

static const gchar agent_xml[] =
"<node><interface name='org.bluez.Agent1'>"
"<method name='Release'/>"
"<method name='RequestPinCode'>"
"<arg type='o' direction='in'/><arg type='s' direction='out'/>"
"</method>"
"<method name='DisplayPinCode'>"
"<arg type='o' direction='in'/><arg type='s' direction='in'/>"
"</method>"
"<method name='RequestPasskey'>"
"<arg type='o' direction='in'/><arg type='u' direction='out'/>"
"</method>"
"<method name='DisplayPasskey'>"
"<arg type='o' direction='in'/><arg type='u' direction='in'/>"
"<arg type='q' direction='in'/>"
"</method>"
"<method name='RequestConfirmation'>"
"<arg type='o' direction='in'/><arg type='u' direction='in'/>"
"</method>"
"<method name='RequestAuthorization'><arg type='o' direction='in'/>"
"</method>"
"<method name='AuthorizeService'>"
"<arg type='o' direction='in'/><arg type='s' direction='in'/>"
"</method>"
"<method name='Cancel'/>"
"</interface></node>";

static void agent_call(GDBusConnection *connection,
    const gchar *sender, const gchar *object_path,
    const gchar *interface_name, const gchar *method,
    GVariant *params, GDBusMethodInvocation *invocation,
    gpointer data)
{
    (void)connection; (void)object_path;
    (void)interface_name; (void)data;

    /* Accept Agent1 requests only from the BlueZ service owner. */
    GVariant *owner_reply = g_dbus_connection_call_sync(
        bus, "org.freedesktop.DBus", "/org/freedesktop/DBus",
        "org.freedesktop.DBus", "GetNameOwner",
        g_variant_new("(s)", BLUEZ), G_VARIANT_TYPE("(s)"),
        G_DBUS_CALL_FLAGS_NONE, 2000, NULL, NULL);

    const gchar *owner = NULL;

    if (owner_reply)
        g_variant_get(owner_reply, "(&s)", &owner);

    gboolean authorized = owner && g_str_equal(owner, sender);

    if (owner_reply) g_variant_unref(owner_reply);

    if (!authorized) {
        g_dbus_method_invocation_return_dbus_error(
            invocation, "org.bluez.Error.Rejected",
            "Caller is not BlueZ");
        return;
    }

    const gchar *device = NULL, *pin = NULL;
    guint32 passkey = 0;
    guint16 entered = 0;
    gboolean ok = TRUE;
    gchar *text = NULL;

    if (g_str_equal(method, "RequestPinCode")
        || g_str_equal(method, "RequestPasskey")) {

        gchar *value = request_input("Bluetooth pairing code");

        if (value && *value) {

            if (g_str_equal(method, "RequestPinCode")
                && strlen(value) <= 16) {

                g_dbus_method_invocation_return_value(
                    invocation, g_variant_new("(s)", value));
                g_free(value);
                return;

            } else if (g_str_equal(method, "RequestPasskey")) {
                gchar *end = NULL;
                guint64 number = g_ascii_strtoull(value, &end, 10);

                if (end && !*end && number <= 999999) {
                    g_dbus_method_invocation_return_value(
                        invocation, g_variant_new("(u)", (guint32)number));
                    g_free(value);
                    return;
                }
            }
        }

        g_free(value);
        ok = FALSE;

    } else if (g_str_equal(method, "RequestConfirmation")) {

        g_variant_get(params, "(&ou)", &device, &passkey);
        text = g_strdup_printf(
            "Confirm that the device displays code %06u.", passkey);
        ok = confirm(text);

    } else if (g_str_equal(method, "DisplayPasskey")) {

        g_variant_get(params, "(&ouq)", &device, &passkey, &entered);
        text = g_strdup_printf("Enter %06u on your device (%u entered)",
                               passkey, entered);
        status(text);

    } else if (g_str_equal(method, "DisplayPinCode")) {

        g_variant_get(params, "(&o&s)", &device, &pin);
        text = g_strdup_printf("Enter %s on your device", pin);
        status(text);

    } else if (g_str_equal(method, "RequestAuthorization")
            || g_str_equal(method, "AuthorizeService")) {

        ok = confirm("Allow this Bluetooth pairing or service request?");

    } else if (g_str_equal(method, "Cancel")) {

        if (agent_dialog)
            gtk_dialog_response(GTK_DIALOG(agent_dialog),
                                GTK_RESPONSE_CANCEL);
        status("Pairing cancelled");

    } else if (g_str_equal(method, "Release")) {

        agent_ready = FALSE;

    } else {
        ok = FALSE;
    }

    g_free(text);

    if (ok)
        g_dbus_method_invocation_return_value(invocation, NULL);
    else
        g_dbus_method_invocation_return_dbus_error(
            invocation, "org.bluez.Error.Rejected",
            "Pairing rejected by user");
}

static const GDBusInterfaceVTable agent_vtable = {
    .method_call = agent_call
};

static void register_agent(void)
{
    GError *error = NULL;
    GDBusNodeInfo *node = g_dbus_node_info_new_for_xml(agent_xml, &error);

    if (!node) {
        g_clear_error(&error);
        return;
    }

    guint registration = g_dbus_connection_register_object(
        bus, AGENT_PATH, node->interfaces[0],
        &agent_vtable, NULL, NULL, &error);

    g_dbus_node_info_unref(node);

    if (registration) {
        GVariant *reply = g_dbus_connection_call_sync(
            bus, BLUEZ, "/org/bluez", "org.bluez.AgentManager1",
            "RegisterAgent",
            g_variant_new("(os)", AGENT_PATH, "KeyboardDisplay"),
            NULL, G_DBUS_CALL_FLAGS_NONE, 3000, NULL, &error);

        if (reply) {
            agent_ready = TRUE;
            g_variant_unref(reply);
        }
    }

    if (error) {
        status(error->message);
        g_error_free(error);
    }
}

static void clicked(GtkButton *button, gpointer data)
{
    (void)button;
    const gchar *action = data;

    if (g_str_equal(action, "power")) {

        operation(adapter_path, "org.freedesktop.DBus.Properties",
            "Set", g_variant_new("(ssv)", ADAPTER,
            "Powered", g_variant_new_boolean(!powered)),
            "Changing Bluetooth power...", 0);

    } else if (g_str_equal(action, "scan")) {

        operation(adapter_path, ADAPTER,
            scanning ? "StopDiscovery" : "StartDiscovery",
            NULL, scanning ? "Stopping scan..." : "Starting scan...",
            scanning ? -1 : 1);

    } else {

        Selected d;

        if (!selected(&d)) return;

        if (g_str_equal(action, "pair"))
            operation(d.path, DEVICE, "Pair",
                      NULL, "Pairing...", 0);

        else if (g_str_equal(action, "connect"))
            operation(d.path, DEVICE,
                      d.connected ? "Disconnect" : "Connect",
                      NULL, d.connected ? "Disconnecting..." :
                      "Connecting...", 0);

        else if (g_str_equal(action, "trust"))
            operation(d.path, "org.freedesktop.DBus.Properties",
                "Set", g_variant_new("(ssv)", DEVICE,
                "Trusted", g_variant_new_boolean(!d.trusted)),
                "Updating device trust...", 0);

        else if (g_str_equal(action, "forget")) {
            gchar *question = g_strdup_printf("Forget %s?", d.name);

            if (confirm(question))
                operation(adapter_path, ADAPTER, "RemoveDevice",
                    g_variant_new("(o)", d.path), "Removing device...", 0);

            g_free(question);

        } else if (g_str_equal(action, "output") && audio_sink) {
            gchar *argv[] = {"pactl", "set-default-sink", audio_sink, NULL};
            gchar *out = pactl(argv);
            status(out ? "Bluetooth audio selected" : "Could not select output");
            g_free(out);
        }

        clear_selected(&d);
    }
}

static gboolean apply_volume(gpointer data)
{
    (void)data;
    volume_timer = 0;

    if (pending_sink) {
        gchar *level = g_strdup_printf("%d%%", pending_volume);
        gchar *argv[] = {"pactl", "set-sink-volume",
                         pending_sink, level, NULL};

        gchar *out = pactl(argv);
        if (!out) status("Could not adjust headset volume");

        g_free(out);
        g_free(level);
        g_clear_pointer(&pending_sink, g_free);
    }

    return G_SOURCE_REMOVE;
}

static void volume_changed(GtkRange *range, gpointer data)
{
    (void)data;
    if (refreshing || !audio_sink) return;

    if (volume_timer)
        g_source_remove(volume_timer);

    g_free(pending_sink);
    pending_sink = g_strdup(audio_sink);
    pending_volume = (gint)gtk_range_get_value(range);

    volume_timer = g_timeout_add(150, apply_volume, NULL);
}

static GtkWidget *button(GtkWidget *box, const gchar *label,
                         const gchar *action)
{
    GtkWidget *widget = gtk_button_new_with_label(label);
    g_signal_connect(widget, "clicked", G_CALLBACK(clicked),
                     (gpointer)action);
    gtk_box_pack_start(GTK_BOX(box), widget, TRUE, TRUE, 0);
    return widget;
}

static void selection_changed(GtkTreeSelection *sel, gpointer data)
{
    (void)sel; (void)data;
    update_controls();
}

static gboolean escape_key(GtkWidget *widget, GdkEventKey *event,
                           gpointer data)
{
    (void)data;

    if (event->keyval == GDK_KEY_Escape) {
        gtk_widget_destroy(widget);
        return TRUE;
    }

    return FALSE;
}

static void closing(GtkWidget *widget, gpointer data)
{
    (void)widget; (void)data;

    if (refresh_timer) g_source_remove(refresh_timer);
    if (volume_timer) g_source_remove(volume_timer);

    if (scanning && adapter_path && bus)
        g_dbus_connection_call_sync(bus, BLUEZ, adapter_path, ADAPTER,
            "StopDiscovery", NULL, NULL, G_DBUS_CALL_FLAGS_NONE,
            1500, NULL, NULL);

    window = NULL;
}

static void activate(GtkApplication *app, gpointer data)
{
    (void)data;

    /* Second activation toggles the existing window closed. */
    if (window) {
        gtk_widget_destroy(window);
        return;
    }

    window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "SableLinux Bluetooth");
    gtk_window_set_default_size(GTK_WINDOW(window), 560, 380);
    gtk_window_set_decorated(GTK_WINDOW(window), FALSE);

    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_name(root, "sable-bluetooth");
    gtk_container_set_border_width(GTK_CONTAINER(root), 12);
    gtk_container_add(GTK_CONTAINER(window), root);

    GtkWidget *header = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    GtkWidget *title = gtk_label_new("Bluetooth Manager");
    GtkWidget *close = gtk_button_new_with_label("Close");

    gtk_box_pack_start(GTK_BOX(header), title, TRUE, TRUE, 0);
    gtk_box_pack_end(GTK_BOX(header), close, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(root), header, FALSE, FALSE, 0);
    g_signal_connect_swapped(close, "clicked",
                             G_CALLBACK(gtk_widget_destroy), window);

    summary = gtk_label_new("Initializing Bluetooth...");
    gtk_box_pack_start(GTK_BOX(root), summary, FALSE, FALSE, 0);

    GtkWidget *top = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    gtk_box_pack_start(GTK_BOX(root), top, FALSE, FALSE, 0);

    power_btn = button(top, "Power", "power");
    scan_btn = button(top, "Scan", "scan");

    store = gtk_list_store_new(NCOLS,
        G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING,
        G_TYPE_BOOLEAN, G_TYPE_BOOLEAN, G_TYPE_BOOLEAN);

    GtkWidget *view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(store));
    const gchar *labels[] = {"Device", "Address", "Status"};

    for (gint i = 0; i < 3; i++) {
        GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
        gtk_tree_view_insert_column_with_attributes(
            GTK_TREE_VIEW(view), -1, labels[i], renderer,
            "text", i, NULL);
    }

    selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(view));
    g_signal_connect(selection, "changed",
                     G_CALLBACK(selection_changed), NULL);

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scroll), view);
    gtk_box_pack_start(GTK_BOX(root), scroll, TRUE, TRUE, 0);

    GtkWidget *actions = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    gtk_box_pack_start(GTK_BOX(root), actions, FALSE, FALSE, 0);

    pair_btn = button(actions, "Pair", "pair");
    connect_btn = button(actions, "Connect", "connect");
    trust_btn = button(actions, "Trust", "trust");
    forget_btn = button(actions, "Forget", "forget");

    GtkWidget *audio = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_box_pack_start(GTK_BOX(root), audio, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(audio),
        gtk_label_new("Volume"), FALSE, FALSE, 0);

    volume = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL,
                                      0, 100, 1);
    gtk_widget_set_hexpand(volume, TRUE);
    gtk_box_pack_start(GTK_BOX(audio), volume, TRUE, TRUE, 0);

    g_signal_connect(volume, "value-changed",
                     G_CALLBACK(volume_changed), NULL);

    output_btn = button(audio, "Use as output", "output");

    message = gtk_label_new("Select a device or start scanning.");
    gtk_label_set_line_wrap(GTK_LABEL(message), TRUE);
    gtk_box_pack_start(GTK_BOX(root), message, FALSE, FALSE, 0);

    GtkCssProvider *css = gtk_css_provider_new();

    gtk_css_provider_load_from_data(css,
        "\nwindow {\n    background-color: #12121a;\n    color: #eee9ff;\n}\n\n#sable-bluetooth {\n    background-color: #12121a;\n    color: #eee9ff;\n    border: 2px solid #7c3aed;\n    padding: 8px;\n}\n\nlabel {\n    color: #eee9ff;\n    font-size: 13px;\n}\n\nbutton {\n    background-image: none;\n    background-color: #252139;\n    color: #eee9ff;\n    border: 1px solid #554476;\n    border-radius: 5px;\n    box-shadow: none;\n    text-shadow: none;\n    min-height: 28px;\n    padding: 3px 8px;\n}\n\nbutton:hover {\n    background-color: #4c1d95;\n    border-color: #a78bfa;\n}\n\nbutton:active {\n    background-color: #6d28d9;\n}\n\nbutton label {\n    color: #eee9ff;\n}\n\nbutton:disabled {\n    background-color: #1c1c27;\n    border-color: #30303d;\n}\n\nbutton:disabled label {\n    color: #85839b;\n}\n\ntreeview.view {\n    background-color: #191923;\n    color: #e5e7eb;\n}\n\ntreeview.view:selected {\n    background-color: #4c1d95;\n    color: #ffffff;\n}\n\ntreeview header button {\n    background-image: none;\n    background-color: #252139;\n    color: #c4b5fd;\n}\n\nscrolledwindow {\n    border: 1px solid #403454;\n    background-color: #191923;\n}\n\nscale trough {\n    background-color: #353047;\n}\n\nscale highlight {\n    background-color: #8b5cf6;\n}\n\nscale slider {\n    background-image: none;\n    background-color: #c4b5fd;\n}\n", -1, NULL);

    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(), GTK_STYLE_PROVIDER(css),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    g_object_unref(css);

    g_signal_connect(window, "key-press-event",
                     G_CALLBACK(escape_key), NULL);
    g_signal_connect(window, "destroy", G_CALLBACK(closing), NULL);

    gtk_widget_show_all(window);

    bus = g_bus_get_sync(G_BUS_TYPE_SYSTEM, NULL, NULL);

    if (bus) {
        register_agent();
        refresh();
        refresh_timer = g_timeout_add_seconds(2, refresh_tick, NULL);
    } else {
        status("Cannot access system D-Bus");
    }
}

static gint report_status(void)
{
    GDBusConnection *connection = g_bus_get_sync(
        G_BUS_TYPE_SYSTEM, NULL, NULL);
    GVariant *managed = connection ? objects(connection) : NULL;
    gboolean found = FALSE, on = FALSE;
    gint connected = 0;

    if (managed) {
        GVariantIter iter;
        const gchar *path;
        GVariant *interfaces;

        g_variant_iter_init(&iter, managed);

        while (g_variant_iter_next(&iter, "{&o@a{sa{sv}}}",
                                   &path, &interfaces)) {

            GVariant *a = g_variant_lookup_value(
                interfaces, ADAPTER, G_VARIANT_TYPE("a{sv}"));

            GVariant *d = g_variant_lookup_value(
                interfaces, DEVICE, G_VARIANT_TYPE("a{sv}"));

            if (a) {
                found = TRUE;
                on |= boolean(a, "Powered");
                g_variant_unref(a);
            }

            if (d) {
                if (boolean(d, "Connected")) connected++;
                g_variant_unref(d);
            }

            g_variant_unref(interfaces);
        }

        g_variant_unref(managed);
    }

    if (!found)
        g_print("{\"text\":\"BT --\",\"class\":\"unavailable\","
                "\"tooltip\":\"Bluetooth unavailable\"}\n");
    else if (!on)
        g_print("{\"text\":\"BT Off\",\"class\":\"off\","
                "\"tooltip\":\"Bluetooth is off\"}\n");
    else
        g_print("{\"text\":\"BT %d\",\"class\":\"%s\","
                "\"tooltip\":\"Bluetooth: %d connected\"}\n",
                connected, connected ? "connected" : "ready",
                connected);

    g_clear_object(&connection);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc == 2 && g_str_equal(argv[1], "--status"))
        return report_status();

    if (argc == 2 && g_str_equal(argv[1], "--toggle"))
        argc = 1;

    GtkApplication *app = gtk_application_new(
        "org.sablelinux.Bluetooth", G_APPLICATION_DEFAULT_FLAGS);

    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);

    gint result = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);
    g_clear_object(&bus);

    return result;
}
