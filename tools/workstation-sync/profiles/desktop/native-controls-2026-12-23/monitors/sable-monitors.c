#include <string.h>
#include <gtk/gtk.h>
#include <gtk-layer-shell.h>

static GtkWidget *readings;
static gchar *collector;
static const gchar *mode;
static GtkWidget *volume_scale, *volume_value;
static GtkWidget *mute_button, *output_name;
static GtkWidget *audio_feedback;
static gboolean updating_volume = FALSE;

static gboolean close_outside(GtkWidget *widget,
                              GdkEventButton *event,
                              gpointer data)
{
    (void)widget;
    (void)event;
    (void)data;
    gtk_main_quit();
    return TRUE;
}

static gboolean key_press(GtkWidget *widget,
                          GdkEventKey *event,
                          gpointer data)
{
    (void)widget;
    (void)data;

    if (event->keyval == GDK_KEY_Escape) {
        gtk_main_quit();
        return TRUE;
    }

    return FALSE;
}

static GtkWidget *make_label(const gchar *text,
                             const gchar *style,
                             gfloat alignment)
{
    GtkWidget *label = gtk_label_new(text);

    gtk_label_set_xalign(GTK_LABEL(label), alignment);

    if (style)
        gtk_style_context_add_class(
            gtk_widget_get_style_context(label), style);

    return label;
}


static gboolean audio_command(const gchar *operation,
                              const gchar *argument,
                              gchar **output)
{
    gchar *args[] = {
        "/usr/bin/wpctl",
        (gchar *)operation,
        "@DEFAULT_AUDIO_SINK@",
        (gchar *)argument,
        NULL
    };

    gint status = 0;

    return g_spawn_sync(
        NULL, args, NULL, 0, NULL, NULL,
        output, NULL, &status, NULL
    ) && status == 0;
}

static void refresh_audio(void)
{
    gchar *output = NULL;

    if (!audio_command("get-volume", NULL, &output)
        || !output) {
        gtk_label_set_text(GTK_LABEL(audio_feedback),
                           "Audio output unavailable");

        gtk_widget_set_sensitive(volume_scale, FALSE);
        gtk_widget_set_sensitive(mute_button, FALSE);
        g_free(output);
        return;
    }

    gchar *start = g_strstr_len(output, -1, "Volume:");

    if (!start) {
        g_free(output);
        return;
    }

    gdouble value = g_ascii_strtod(start + 7, NULL) * 100;
    gboolean muted = strstr(output, "[MUTED]") != NULL;

    updating_volume = TRUE;

    gtk_widget_set_sensitive(volume_scale, TRUE);
    gtk_widget_set_sensitive(mute_button, TRUE);

    gtk_range_set_value(
        GTK_RANGE(volume_scale),
        CLAMP(value, 0.0, 100.0));

    gchar *label = g_strdup_printf("%.0f%%", value);

    gtk_label_set_text(GTK_LABEL(volume_value), label);

    gtk_button_set_label(GTK_BUTTON(mute_button),
        muted ? "Unmute" : "Mute");

    gtk_label_set_text(GTK_LABEL(audio_feedback),
        muted ? "Audio muted" : "");

    updating_volume = FALSE;

    g_free(label);
    g_free(output);

    output = NULL;

    if (audio_command("inspect", NULL, &output)
        && output) {

        gchar **lines = g_strsplit(output, "\n", -1);

        for (gint i = 0; lines[i]; i++) {
            gchar *p = strstr(lines[i], "node.description = ");

            if (p) {
                p = strchr(p, '"');

                if (p) {
                    p++;
                    gchar *end = strrchr(p, '"');
                    if (end)
                        *end = '\0';

                    gtk_label_set_text(
                        GTK_LABEL(output_name), p);
                }

                break;
            }
        }

        g_strfreev(lines);
    }

    g_free(output);
}

static void change_volume(GtkRange *range, gpointer data)
{
    (void)data;

    if (updating_volume)
        return;

    gint value = (gint)(
        gtk_range_get_value(range) + 0.5
    );

    gchar *argument = g_strdup_printf("%d%%", value);

    if (audio_command("set-volume", argument, NULL)) {
        gtk_label_set_text(
            GTK_LABEL(volume_value), argument);
    } else {
        gtk_label_set_text(GTK_LABEL(audio_feedback),
                           "Volume change failed");
    }

    g_free(argument);
}

static void toggle_mute(GtkButton *button, gpointer data)
{
    (void)button;
    (void)data;

    audio_command("set-mute", "toggle", NULL);

    refresh_audio();
}

static void build_audio(void)
{
    gtk_box_pack_start(GTK_BOX(readings),
        make_label("Output device", "section", 0),
        FALSE, FALSE, 3);

    output_name = make_label("Default output", NULL, 0);

    gtk_label_set_line_wrap(
        GTK_LABEL(output_name), TRUE);
    gtk_label_set_max_width_chars(
        GTK_LABEL(output_name), 36);

    gtk_box_pack_start(GTK_BOX(readings),
        output_name, FALSE, FALSE, 5);

    GtkWidget *level = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL, 10);

    volume_scale = gtk_scale_new_with_range(
        GTK_ORIENTATION_HORIZONTAL, 0, 100, 1);

    gtk_scale_set_draw_value(
        GTK_SCALE(volume_scale), FALSE);

    gtk_box_pack_start(GTK_BOX(level),
        volume_scale, TRUE, TRUE, 0);

    volume_value = make_label("—", "value", 1);

    gtk_box_pack_end(GTK_BOX(level),
        volume_value, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(readings),
        level, FALSE, FALSE, 5);

    mute_button = gtk_button_new_with_label("Mute");

    gtk_box_pack_start(GTK_BOX(readings),
        mute_button, FALSE, FALSE, 3);

    audio_feedback = make_label("", "muted", 0);

    gtk_box_pack_start(GTK_BOX(readings),
        audio_feedback, FALSE, FALSE, 0);

    g_signal_connect(volume_scale, "value-changed",
        G_CALLBACK(change_volume), NULL);

    g_signal_connect(mute_button, "clicked",
        G_CALLBACK(toggle_mute), NULL);
}

static gboolean refresh(gpointer data)
{
    (void)data;

    if (g_strcmp0(mode, "audio") == 0) {
        refresh_audio();
        return G_SOURCE_CONTINUE;
    }

    GList *children = gtk_container_get_children(
        GTK_CONTAINER(readings));

    for (GList *item = children; item; item = item->next)
        gtk_widget_destroy(GTK_WIDGET(item->data));

    g_list_free(children);

    gchar *args[] = {collector, (gchar *)mode, NULL};
    gchar *output = NULL;
    gint status = 0;

    gboolean ok = g_spawn_sync(
        NULL, args, NULL, 0, NULL, NULL,
        &output, NULL, &status, NULL);

    if (!ok || status != 0 || !output || !*output) {
        gtk_box_pack_start(GTK_BOX(readings),
            make_label("Sensor readings unavailable",
                       "muted", 0),
            FALSE, FALSE, 5);

        gtk_widget_show_all(readings);
        g_free(output);
        return G_SOURCE_CONTINUE;
    }

    gchar **lines = g_strsplit(output, "\n", -1);
    gchar *previous = NULL;

    for (gint i = 0; lines[i]; i++) {
        gchar **fields = g_strsplit(lines[i], "\t", 4);

        if (g_strv_length(fields) != 4) {
            g_strfreev(fields);
            continue;
        }

        if (g_strcmp0(previous, fields[0]) != 0) {
            if (previous)
                gtk_box_pack_start(GTK_BOX(readings),
                    gtk_separator_new(
                        GTK_ORIENTATION_HORIZONTAL),
                    FALSE, FALSE, 5);

            gtk_box_pack_start(GTK_BOX(readings),
                make_label(fields[0], "section", 0),
                FALSE, FALSE, 3);

            g_free(previous);
            previous = g_strdup(fields[0]);
        }

        GtkWidget *row = gtk_box_new(
            GTK_ORIENTATION_HORIZONTAL, 12);

        GtkWidget *name = make_label(fields[1], NULL, 0);

        gtk_label_set_ellipsize(
            GTK_LABEL(name), PANGO_ELLIPSIZE_END);

        gtk_box_pack_start(GTK_BOX(row),
            name, TRUE, TRUE, 0);

        const gchar *style =
            g_strcmp0(fields[2], "Unavailable") == 0
            ? "muted" : "value";

        gtk_box_pack_end(GTK_BOX(row),
            make_label(fields[2], style, 1),
            FALSE, FALSE, 0);

        gtk_box_pack_start(GTK_BOX(readings),
            row, FALSE, FALSE, 2);

        if (g_strcmp0(fields[3], "-") != 0) {
            GtkWidget *bar = gtk_progress_bar_new();

            gdouble fraction =
                g_ascii_strtod(fields[3], NULL);

            gtk_progress_bar_set_fraction(
                GTK_PROGRESS_BAR(bar),
                CLAMP(fraction, 0.0, 1.0));

            gtk_box_pack_start(GTK_BOX(readings),
                bar, FALSE, FALSE, 0);
        }

        g_strfreev(fields);
    }

    g_free(previous);
    g_strfreev(lines);
    g_free(output);

    gtk_widget_show_all(readings);

    return G_SOURCE_CONTINUE;
}

int main(int argc, char **argv)
{
    gtk_init(&argc, &argv);

    mode = argc > 1 ? argv[1] : "cpu";

    if (g_strcmp0(mode, "cpu") &&
        g_strcmp0(mode, "memory") &&
        g_strcmp0(mode, "audio"))
        return 1;

    gchar *base = g_path_get_dirname(argv[0]);
    collector = g_build_filename(
        base, "desktop-metrics", NULL);
    g_free(base);

    GtkWidget *window =
        gtk_window_new(GTK_WINDOW_TOPLEVEL);

    gtk_widget_set_name(window, "thermal-surface");

    GdkVisual *visual = gdk_screen_get_rgba_visual(
        gtk_widget_get_screen(window));

    if (!visual) {
        g_printerr("Transparent surface unavailable.\n");
        g_free(collector);
        return 1;
    }

    gtk_widget_set_visual(window, visual);
    gtk_window_set_decorated(GTK_WINDOW(window), FALSE);

    gtk_layer_init_for_window(GTK_WINDOW(window));

    gtk_layer_set_layer(GTK_WINDOW(window),
                        GTK_LAYER_SHELL_LAYER_OVERLAY);

    gtk_layer_set_anchor(GTK_WINDOW(window),
                         GTK_LAYER_SHELL_EDGE_TOP, TRUE);
    gtk_layer_set_anchor(GTK_WINDOW(window),
                         GTK_LAYER_SHELL_EDGE_BOTTOM, TRUE);
    gtk_layer_set_anchor(GTK_WINDOW(window),
                         GTK_LAYER_SHELL_EDGE_LEFT, TRUE);
    gtk_layer_set_anchor(GTK_WINDOW(window),
                         GTK_LAYER_SHELL_EDGE_RIGHT, TRUE);

    gtk_layer_set_exclusive_zone(GTK_WINDOW(window), -1);

    gtk_layer_set_keyboard_mode(
        GTK_WINDOW(window),
        GTK_LAYER_SHELL_KEYBOARD_MODE_EXCLUSIVE);

    g_signal_connect(window, "destroy",
                     G_CALLBACK(gtk_main_quit), NULL);

    g_signal_connect(window, "key-press-event",
                     G_CALLBACK(key_press), NULL);

    GtkWidget *overlay = gtk_overlay_new();
    GtkWidget *backdrop = gtk_event_box_new();

    gtk_event_box_set_visible_window(
        GTK_EVENT_BOX(backdrop), FALSE);

    gtk_widget_set_name(backdrop, "thermal-backdrop");

    gtk_widget_set_hexpand(backdrop, TRUE);
    gtk_widget_set_vexpand(backdrop, TRUE);

    gtk_widget_add_events(
        backdrop, GDK_BUTTON_RELEASE_MASK);

    g_signal_connect(backdrop, "button-release-event",
                     G_CALLBACK(close_outside), NULL);

    gtk_container_add(GTK_CONTAINER(overlay), backdrop);

    GtkWidget *panel = gtk_event_box_new();

    gtk_widget_set_name(panel, "thermal-panel");
    gtk_widget_set_halign(panel, GTK_ALIGN_END);
    gtk_widget_set_valign(panel, GTK_ALIGN_START);
    gtk_widget_set_margin_top(panel, 36);
    gtk_widget_set_margin_end(panel, 8);
    gtk_widget_set_size_request(panel, 345, -1);

    GtkWidget *body = gtk_box_new(
        GTK_ORIENTATION_VERTICAL, 6);

    gtk_container_set_border_width(
        GTK_CONTAINER(body), 12);

    gtk_box_pack_start(GTK_BOX(body),
        make_label(
            g_strcmp0(mode, "cpu") == 0
                ? "CPU Monitor"
                : g_strcmp0(mode, "memory") == 0
                    ? "Memory Monitor" : "Audio Control",
            "heading", 0),
        FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(body),
        make_label(g_get_host_name(), "muted", 0),
        FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(body),
        gtk_separator_new(GTK_ORIENTATION_HORIZONTAL),
        FALSE, FALSE, 3);

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);

    gtk_scrolled_window_set_policy(
        GTK_SCROLLED_WINDOW(scroll),
        GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);

    gtk_scrolled_window_set_min_content_height(
        GTK_SCROLLED_WINDOW(scroll), 80);

    gtk_scrolled_window_set_max_content_height(
        GTK_SCROLLED_WINDOW(scroll), 440);

    gtk_scrolled_window_set_propagate_natural_height(
        GTK_SCROLLED_WINDOW(scroll), TRUE);

    readings = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);

    if (g_strcmp0(mode, "audio") == 0)
        build_audio();

    gtk_container_add(GTK_CONTAINER(scroll), readings);

    gtk_box_pack_start(GTK_BOX(body),
        scroll, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(body),
        make_label(
            g_strcmp0(mode, "audio") == 0
                ? "Changes apply immediately"
                : "Live readings · Refresh every 2 seconds",
                   "muted", 0),
        FALSE, FALSE, 4);

    gtk_container_add(GTK_CONTAINER(panel), body);
    gtk_overlay_add_overlay(GTK_OVERLAY(overlay), panel);

    gtk_overlay_set_overlay_pass_through(
        GTK_OVERLAY(overlay), panel, FALSE);

    gtk_container_add(GTK_CONTAINER(window), overlay);

    GtkCssProvider *css = gtk_css_provider_new();

    gtk_css_provider_load_from_data(css,
        "* { font-family: 'DejaVu Sans'; font-size: 11px; }"
        "#thermal-surface, #thermal-backdrop {"
        " background-color: transparent;"
        " background-image: none; }"
        "#thermal-panel {"
        " background: #111116;"
        " border: 1px solid #8965bd;"
        " border-radius: 9px; }"
        "label { color: #dddddf; }"
        ".heading { font-size: 16px; font-weight: bold;"
        " color: #e4d7ff; }"
        ".section { font-weight: bold;"
        " color: #b79be8; }"
        ".value { color: #ded1f7; font-weight: bold; }"
        ".muted { color: #92909c; font-size: 10px; }"
        "separator { background: #40354e; min-height: 1px; }"
        "button { background-image: none;"
        " background: #20192c; color: #ded1f7;"
        " border: 1px solid #8060bd;"
        " border-radius: 5px; padding: 5px; }"
        "button:hover { background: #38254d; }"
        "scale trough { background: #30293a;"
        " min-height: 7px; border-radius: 4px; }"
        "scale highlight { background: #a17ad9;"
        " border-radius: 4px; }"
        "scale slider { background: #d5baff;"
        " min-width: 14px; min-height: 14px;"
        " border-radius: 8px; }"
        "viewport, scrolledwindow { background: transparent; }"
        "progressbar trough {"
        " background: #30293a; border: none;"
        " border-radius: 3px; min-height: 5px; }"
        "progressbar progress {"
        " background: #a17ad9; border: none;"
        " border-radius: 3px; min-height: 5px; }",
        -1, NULL);

    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(),
        GTK_STYLE_PROVIDER(css),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    refresh(NULL);

    guint timer = g_timeout_add_seconds(2, refresh, NULL);

    gtk_widget_show_all(window);
    gtk_main();

    g_source_remove(timer);
    g_object_unref(css);
    g_free(collector);

    return 0;
}
