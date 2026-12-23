#include <gtk/gtk.h>
#include <gtk-layer-shell.h>
#include <string.h>

static gchar *controller;
static GtkWidget *feedback;

static gboolean escape_key(GtkWidget *w, GdkEventKey *e,
                           gpointer data)
{
    (void)w;
    (void)data;

    if (e->keyval == GDK_KEY_Escape) {
        gtk_main_quit();
        return TRUE;
    }

    return FALSE;
}

static void select_layout(GtkButton *button, gpointer data)
{
    (void)button;

    gchar *args[] = {controller, (gchar *)data, NULL};
    gchar *out = NULL;
    gchar *err = NULL;
    gint status = 0;
    GError *error = NULL;

    gboolean ok = g_spawn_sync(
        NULL, args, NULL, 0, NULL, NULL,
        &out, &err, &status, &error);

    if (ok && status == 0) {
        gtk_main_quit();
    } else {
        gtk_label_set_text(GTK_LABEL(feedback),
            error ? error->message :
            (err ? err : "Layout change failed"));

        gtk_widget_show(feedback);
    }

    g_clear_error(&error);
    g_free(out);
    g_free(err);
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

    gchar *base = g_path_get_dirname(argv[0]);

    controller = g_build_filename(
        base, "layout-control", NULL);

    g_free(base);

    gchar *current = NULL;
    gchar *args[] = {controller, "current", NULL};

    g_spawn_sync(NULL, args, NULL, 0, NULL, NULL,
        &current, NULL, NULL, NULL);

    if (current)
        g_strstrip(current);

    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);

    
    gtk_widget_set_name(window, "sable-dismiss-surface");

    GdkVisual *visual = gdk_screen_get_rgba_visual(
        gtk_widget_get_screen(window));

    if (!visual) {
        g_printerr("Transparent surface unavailable.\n");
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


    gtk_layer_set_keyboard_mode(GTK_WINDOW(window),
        GTK_LAYER_SHELL_KEYBOARD_MODE_EXCLUSIVE);

    g_signal_connect(window, "destroy",
        G_CALLBACK(gtk_main_quit), NULL);

    g_signal_connect(window, "key-press-event",
        G_CALLBACK(escape_key), NULL);

    

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);

    mount_popup(window, box, GTK_ALIGN_START, "sable-layout");

    const gchar *labels[] = {
        "Tabbed",
        "Stacked",
        "Horizontal tiling",
        "Vertical tiling",
        "Fullscreen toggle",
        "Float window", "Return to tiling"
    };

    const gchar *actions[] = {
        "tabbed", "stacking", "splith", "splitv",
        "fullscreen", "float", "unfloat"
    };

    for (int i = 0; i < 7; i++) {
        if (i == 4) {
            gtk_box_pack_start(GTK_BOX(box),
                gtk_separator_new(GTK_ORIENTATION_HORIZONTAL),
                FALSE, FALSE, 3);
        }

        const gchar *mode =
            i == 1 ? "stacked" : actions[i];

        gboolean selected =
            i < 4 && current && !strcmp(current, mode);

        gchar *title = g_strdup_printf(
            "%s  %s", selected ? "✓" : "  ", labels[i]);

        GtkWidget *button = gtk_button_new_with_label(title);

        gtk_label_set_xalign(
            GTK_LABEL(gtk_bin_get_child(GTK_BIN(button))), 0);

        gtk_widget_set_size_request(button, 190, 27);

        if (selected)
            gtk_style_context_add_class(
                gtk_widget_get_style_context(button),
                "selected");

        g_signal_connect(button, "clicked",
            G_CALLBACK(select_layout), (gpointer)actions[i]);

        gtk_box_pack_start(GTK_BOX(box), button, FALSE, FALSE, 0);

        g_free(title);
    }

    feedback = gtk_label_new("");
    gtk_label_set_line_wrap(GTK_LABEL(feedback), TRUE);
    gtk_label_set_max_width_chars(GTK_LABEL(feedback), 30);

    gtk_box_pack_start(GTK_BOX(box), feedback, FALSE, FALSE, 0);

    GtkCssProvider *css = gtk_css_provider_new();

    gtk_css_provider_load_from_data(css,
        "#sable-dismiss-surface, #sable-backdrop {"
        " background-color: transparent;"
        " background-image: none; }"
        "* { font-family: 'DejaVu Sans Mono'; font-size: 11px; }"
        "#sable-layout { background: #08080b;"
        " border: 1px solid #8060bd; }"
        "button { background-image: none;"
        " background-color: #101014; color: #dddddd;"
        " border: 1px solid #555555; border-radius: 5px;"
        " min-height: 0; padding: 4px 8px;"
        " box-shadow: none; text-shadow: none; }"
        "button:hover, button:focus {"
        " background-color: #292238; border-color: #a17bd8; }"
        "button.selected { background-color: #38254d;"
        " border-color: #9765df; color: #b2efbd; }"
        "label { color: #dddddd; }",
        -1, NULL);

    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(),
        GTK_STYLE_PROVIDER(css),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    gtk_widget_show_all(window);
    gtk_widget_hide(feedback);

    gtk_main();

    g_free(current);
    g_free(controller);

    return 0;
}
