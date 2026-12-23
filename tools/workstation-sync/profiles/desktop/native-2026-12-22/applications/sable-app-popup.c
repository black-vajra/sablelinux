#include <gtk/gtk.h>
#include <gtk-layer-shell.h>
#include <gio/gio.h>

static GtkWidget *stack;
static GtkWidget *search;
static GtkWidget *app_list;
static gchar *base;

static gboolean escape_key(GtkWidget *w, GdkEventKey *e, gpointer data)
{
    (void)w;
    (void)data;

    if (e->keyval == GDK_KEY_Escape) {
        gtk_main_quit();
        return TRUE;
    }

    return FALSE;
}

static GtkWidget *make_button(const gchar *title,
                              const gchar *file,
                              GIcon *icon)
{
    GtkWidget *button = gtk_button_new();
    GtkWidget *row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 7);
    GtkWidget *image = NULL;
    GtkWidget *label = gtk_label_new(title);

    if (file) {
        GdkPixbuf *pixbuf =
            gdk_pixbuf_new_from_file_at_scale(
                file, 18, 18, TRUE, NULL);

        if (pixbuf) {
            image = gtk_image_new_from_pixbuf(pixbuf);
            g_object_unref(pixbuf);
        }
    }

    if (!image && icon) {
        image = gtk_image_new_from_gicon(
            icon, GTK_ICON_SIZE_MENU);
    }

    if (!image)
        image = gtk_label_new("◆");

    gtk_label_set_ellipsize(
        GTK_LABEL(label), PANGO_ELLIPSIZE_END);

    gtk_box_pack_start(
        GTK_BOX(row), image, FALSE, FALSE, 0);

    gtk_box_pack_start(
        GTK_BOX(row), label, TRUE, TRUE, 0);

    gtk_widget_set_halign(label, GTK_ALIGN_START);

    gtk_container_add(GTK_CONTAINER(button), row);
    gtk_widget_set_size_request(button, 130, 28);

    return button;
}

static void launch_pinned(GtkButton *button, gpointer data)
{
    (void)button;

    gchar *dispatcher = g_build_filename(
        base, "launch-app", NULL);

    gchar *args[] = {
        dispatcher,
        (gchar *)data,
        NULL
    };

    GError *error = NULL;

    if (g_spawn_async(NULL, args, NULL, 0,
                      NULL, NULL, NULL, &error)) {
        gtk_main_quit();
    } else {
        g_printerr("%s\n", error->message);
        g_error_free(error);
    }

    g_free(dispatcher);
}

static void launch_desktop(GtkButton *button, gpointer data)
{
    (void)data;

    GAppInfo *app = g_object_get_data(
        G_OBJECT(button), "desktop-app");

    GdkAppLaunchContext *ctx =
        gdk_display_get_app_launch_context(
            gdk_display_get_default());

    GError *error = NULL;

    if (g_app_info_launch(app, NULL,
            G_APP_LAUNCH_CONTEXT(ctx), &error)) {
        gtk_main_quit();
    } else {
        g_printerr("%s\n", error->message);
        g_error_free(error);
    }

    g_object_unref(ctx);
}

static gboolean filter_app(GtkListBoxRow *row, gpointer data)
{
    (void)data;

    const gchar *name = g_object_get_data(
        G_OBJECT(row), "search-name");

    gchar *query = g_utf8_casefold(
        gtk_entry_get_text(GTK_ENTRY(search)), -1);

    gboolean match = name && strstr(name, query);

    g_free(query);

    return match;
}

static void search_changed(GtkSearchEntry *entry, gpointer data)
{
    (void)entry;
    (void)data;

    gtk_list_box_invalidate_filter(
        GTK_LIST_BOX(app_list));
}

static void show_all_apps(GtkButton *button, gpointer data)
{
    (void)button;
    (void)data;

    gtk_stack_set_visible_child_name(
        GTK_STACK(stack), "all");

    gtk_widget_grab_focus(search);
}

static void show_favorites(GtkButton *button, gpointer data)
{
    (void)button;
    (void)data;

    gtk_stack_set_visible_child_name(
        GTK_STACK(stack), "favorites");
}

static gint compare_apps(gconstpointer a, gconstpointer b)
{
    return g_utf8_collate(
        g_app_info_get_display_name(G_APP_INFO(a)),
        g_app_info_get_display_name(G_APP_INFO(b)));
}


static gboolean dismiss_outside(GtkWidget *w,
                                GdkEventButton *event,
                                gpointer data)
{
    (void)w;
    (void)event;
    (void)data;
    gtk_main_quit();
    return TRUE;
}

static void mount_popup(GtkWidget *window,
                        GtkWidget *content,
                        GtkAlign alignment,
                        const gchar *name)
{
    GtkWidget *overlay = gtk_overlay_new();
    GtkWidget *backdrop = gtk_event_box_new();

    gtk_event_box_set_visible_window(
        GTK_EVENT_BOX(backdrop), FALSE);

    gtk_widget_set_name(backdrop, "sable-backdrop");
    gtk_widget_set_hexpand(backdrop, TRUE);
    gtk_widget_set_vexpand(backdrop, TRUE);

    gtk_widget_add_events(backdrop,
        GDK_BUTTON_PRESS_MASK | GDK_BUTTON_RELEASE_MASK);

    g_signal_connect(backdrop, "button-release-event",
        G_CALLBACK(dismiss_outside), NULL);

    gtk_container_add(GTK_CONTAINER(overlay), backdrop);

    GtkWidget *panel = gtk_event_box_new();

    gtk_widget_set_name(panel, name);
    gtk_widget_set_halign(panel, alignment);
    gtk_widget_set_valign(panel, GTK_ALIGN_END);
    gtk_widget_set_margin_start(panel, 6);
    gtk_widget_set_margin_end(panel, 6);
    gtk_widget_set_margin_bottom(panel, 32);

    gtk_container_set_border_width(GTK_CONTAINER(panel), 7);
    gtk_container_add(GTK_CONTAINER(panel), content);

    gtk_overlay_add_overlay(GTK_OVERLAY(overlay), panel);

    gtk_overlay_set_overlay_pass_through(
        GTK_OVERLAY(overlay), panel, FALSE);

    gtk_container_add(GTK_CONTAINER(window), overlay);
}

int main(int argc, char **argv)
{
    gtk_init(&argc, &argv);

    base = g_path_get_dirname(argv[0]);

    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);

    gtk_window_set_decorated(GTK_WINDOW(window), FALSE);
    
    gtk_widget_set_name(window, "sable-dismiss-surface");

    GdkVisual *visual = gdk_screen_get_rgba_visual(
        gtk_widget_get_screen(window));

    if (!visual) {
        g_printerr("Transparent surface unavailable.\n");
        return 1;
    }

    gtk_widget_set_visual(window, visual);


    gtk_layer_init_for_window(GTK_WINDOW(window));

    gtk_layer_set_layer(
        GTK_WINDOW(window), GTK_LAYER_SHELL_LAYER_OVERLAY);

    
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

    g_signal_connect(window, "key-press-event",
        G_CALLBACK(escape_key), NULL);

    g_signal_connect(window, "destroy",
        G_CALLBACK(gtk_main_quit), NULL);

    

    stack = gtk_stack_new();

    gtk_stack_set_homogeneous(GTK_STACK(stack), FALSE);

    mount_popup(window, stack, GTK_ALIGN_END, "sable-popup");

    GtkWidget *grid = gtk_grid_new();

    gtk_grid_set_row_spacing(GTK_GRID(grid), 5);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 5);
    gtk_grid_set_column_homogeneous(GTK_GRID(grid), TRUE);

    const gchar *names[] = {
        "Foot", "Firefox", "Thunar", "Geany",
        "Celluloid", "MPV", "Ardour", "Record",
        "Calendar", "All Applications"
    };

    const gchar *ids[] = {
        "foot", "firefox", "thunar", "geany",
        "celluloid", "mpv", "ardour", "record",
        "calendar", "apps"
    };

    for (int i = 0; i < 10; i++) {
        gchar *filename = g_strdup_printf("%s.png", ids[i]);

        gchar *path = g_build_filename(
            base, "icons", filename, NULL);

        GtkWidget *button = make_button(
            names[i], path, NULL);

        gtk_grid_attach(GTK_GRID(grid), button,
            i % 2, i / 2, 1, 1);

        if (i == 9)
            g_signal_connect(button, "clicked",
                G_CALLBACK(show_all_apps), NULL);
        else
            g_signal_connect(button, "clicked",
                G_CALLBACK(launch_pinned), (gpointer)ids[i]);

        g_free(filename);
        g_free(path);
    }

    gtk_stack_add_named(
        GTK_STACK(stack), grid, "favorites");

    GtkWidget *all = gtk_box_new(
        GTK_ORIENTATION_VERTICAL, 5);

    GtkWidget *back = gtk_button_new_with_label("‹ Favorites");

    g_signal_connect(back, "clicked",
        G_CALLBACK(show_favorites), NULL);

    gtk_box_pack_start(GTK_BOX(all), back, FALSE, FALSE, 0);

    search = gtk_search_entry_new();

    gtk_entry_set_placeholder_text(
        GTK_ENTRY(search), "Search applications");

    gtk_box_pack_start(GTK_BOX(all), search, FALSE, FALSE, 0);

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);

    gtk_widget_set_size_request(scroll, 280, 290);

    gtk_scrolled_window_set_policy(
        GTK_SCROLLED_WINDOW(scroll),
        GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);

    app_list = gtk_list_box_new();

    gtk_list_box_set_selection_mode(
        GTK_LIST_BOX(app_list), GTK_SELECTION_NONE);

    GList *apps = g_list_sort(
        g_app_info_get_all(), compare_apps);

    for (GList *l = apps; l; l = l->next) {
        GAppInfo *app = G_APP_INFO(l->data);

        if (!g_app_info_should_show(app))
            continue;

        const gchar *name = g_app_info_get_display_name(app);

        GtkWidget *button = make_button(
            name, NULL, g_app_info_get_icon(app));

        g_object_set_data_full(G_OBJECT(button),
            "desktop-app", g_object_ref(app),
            g_object_unref);

        g_signal_connect(button, "clicked",
            G_CALLBACK(launch_desktop), NULL);

        gtk_list_box_insert(GTK_LIST_BOX(app_list), button, -1);

        g_object_set_data_full(
            G_OBJECT(gtk_widget_get_parent(button)),
            "search-name",
            g_utf8_casefold(name, -1),
            g_free);
    }

    g_list_free_full(apps, g_object_unref);

    gtk_list_box_set_filter_func(
        GTK_LIST_BOX(app_list), filter_app, NULL, NULL);

    g_signal_connect(search, "search-changed",
        G_CALLBACK(search_changed), NULL);

    gtk_container_add(GTK_CONTAINER(scroll), app_list);

    gtk_box_pack_start(GTK_BOX(all), scroll, TRUE, TRUE, 0);

    gtk_stack_add_named(GTK_STACK(stack), all, "all");

    GtkCssProvider *css = gtk_css_provider_new();

    gtk_css_provider_load_from_data(css,
        "#sable-dismiss-surface, #sable-backdrop {"
        " background-color: transparent;"
        " background-image: none; }"
        "* { font-family: 'DejaVu Sans Mono'; font-size: 11px; }"
        "#sable-popup { background: #08080b;"
        " border: 1px solid #8060bd; }"
        "button { background-image: none;"
        " background-color: #101014; color: #dddddd;"
        " border: 1px solid #555555; border-radius: 5px;"
        " min-height: 0; padding: 4px 7px;"
        " box-shadow: none; text-shadow: none; }"
        "button:hover, button:focus {"
        " background-color: #292238;"
        " border-color: #a17bd8; }"
        "list, row, viewport { background: #08080b; }"
        "entry { background: #17151f; color: #dddddd; }",
        -1, NULL);

    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(),
        GTK_STYLE_PROVIDER(css),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    gtk_widget_show_all(window);

    gtk_stack_set_visible_child_name(
        GTK_STACK(stack), "favorites");

    gtk_main();

    g_free(base);

    return 0;
}
