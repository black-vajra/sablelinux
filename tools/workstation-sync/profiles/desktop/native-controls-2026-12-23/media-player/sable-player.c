#include <gtk/gtk.h>
#include <epoxy/gl.h>
#include <epoxy/egl.h>
#include <mpv/client.h>
#include <mpv/render_gl.h>
#include <locale.h>
#include <dlfcn.h>

static mpv_handle *player;
static mpv_render_context *renderer;
static GtkWidget *window, *area, *welcome;
static GtkWidget *seekbar, *volume, *play, *stop;
static GtkWidget *status, *message;
static gint pending;
static gint alive = 1;

static gboolean updating;
static gboolean active;

static gboolean redraw(gpointer unused)
{
    g_atomic_int_set(&pending, 0);
    if (g_atomic_int_get(&alive) && renderer)
        gtk_gl_area_queue_render(GTK_GL_AREA(area));
    return G_SOURCE_REMOVE;
}

static void update_callback(void *unused)
{
    if (g_atomic_int_get(&alive) &&
        g_atomic_int_compare_and_exchange(&pending, 0, 1))
        g_idle_add(redraw, NULL);
}

static void *get_proc(void *unused, const char *name)
{
    void *address = dlsym(RTLD_DEFAULT, name);
    if (!address)
        address = (void *)eglGetProcAddress(name);
    return address;
}

static void realize(GtkGLArea *surface, gpointer unused)
{
    gtk_gl_area_make_current(surface);

    if (gtk_gl_area_get_error(surface))
        return;

    mpv_opengl_init_params init = {
        .get_proc_address = get_proc,
        .get_proc_address_ctx = NULL
    };

    mpv_render_param params[] = {
        {MPV_RENDER_PARAM_API_TYPE, MPV_RENDER_API_TYPE_OPENGL},
        {MPV_RENDER_PARAM_OPENGL_INIT_PARAMS, &init},
        {MPV_RENDER_PARAM_INVALID, NULL}
    };

    int result = mpv_render_context_create(
        &renderer, player, params);

    if (result < 0) {
        g_printerr("Renderer: %s\n", mpv_error_string(result));

        gtk_label_set_text(GTK_LABEL(message),
                           mpv_error_string(result));
        return;
    }

    mpv_render_context_set_update_callback(
        renderer, update_callback, NULL);
}

static void unrealize(GtkGLArea *surface, gpointer unused)
{
    if (renderer) {
        gtk_gl_area_make_current(surface);
        mpv_render_context_set_update_callback(
            renderer, NULL, NULL);
        mpv_render_context_free(renderer);
        renderer = NULL;
    }
}

static gboolean render(GtkGLArea *surface,
                       GdkGLContext *context,
                       gpointer unused)
{
    if (!renderer) {
        glClearColor(0, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT);
        return TRUE;
    }

    GLint framebuffer;
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &framebuffer);

    int scale = gtk_widget_get_scale_factor(area);

    mpv_opengl_fbo fbo = {
        .fbo = framebuffer,
        .w = gtk_widget_get_allocated_width(area) * scale,
        .h = gtk_widget_get_allocated_height(area) * scale,
        .internal_format = 0
    };

    int flip = 1;

    mpv_render_param params[] = {
        {MPV_RENDER_PARAM_OPENGL_FBO, &fbo},
        {MPV_RENDER_PARAM_FLIP_Y, &flip},
        {MPV_RENDER_PARAM_INVALID, NULL}
    };

    mpv_render_context_render(renderer, params);
    return TRUE;
}

static void load_media(const char *path)
{
    if (!renderer)
        return;

    const char *args[] = {"loadfile", path, NULL};

    mpv_command_async(player, 1, args);
}

static void open_file(GtkButton *button, gpointer unused)
{
    GtkWidget *dialog = gtk_file_chooser_dialog_new(
        "Open Media",
        GTK_WINDOW(window),
        GTK_FILE_CHOOSER_ACTION_OPEN,
        "Cancel", GTK_RESPONSE_CANCEL,
        "Open", GTK_RESPONSE_ACCEPT,
        NULL);

    gtk_file_chooser_set_show_hidden(
        GTK_FILE_CHOOSER(dialog), TRUE);

    gchar *folder = g_build_filename(
        g_get_home_dir(), "Videos", NULL);

    gtk_file_chooser_set_current_folder(
        GTK_FILE_CHOOSER(dialog), folder);

    g_free(folder);

    if (gtk_dialog_run(GTK_DIALOG(dialog)) ==
        GTK_RESPONSE_ACCEPT) {

        gchar *file = gtk_file_chooser_get_filename(
            GTK_FILE_CHOOSER(dialog));

        load_media(file);
        g_free(file);
    }

    gtk_widget_destroy(dialog);
}

static void open_url(GtkButton *button, gpointer unused)
{
    GtkWidget *dialog = gtk_dialog_new_with_buttons(
        "Open URL", GTK_WINDOW(window),
        GTK_DIALOG_MODAL,
        "Cancel", GTK_RESPONSE_CANCEL,
        "Open", GTK_RESPONSE_ACCEPT,
        NULL);

    GtkWidget *entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(
        GTK_ENTRY(entry), "Media URL");

    gtk_container_add(GTK_CONTAINER(
        gtk_dialog_get_content_area(GTK_DIALOG(dialog))), entry);

    gtk_widget_show_all(dialog);

    if (gtk_dialog_run(GTK_DIALOG(dialog)) ==
        GTK_RESPONSE_ACCEPT) {

        const char *url = gtk_entry_get_text(GTK_ENTRY(entry));

        if (*url)
            load_media(url);
    }

    gtk_widget_destroy(dialog);
}

static void toggle_pause(GtkButton *button, gpointer unused)
{
    const char *args[] = {"cycle", "pause", NULL};
    mpv_command_async(player, 0, args);
}

static void stop_media(GtkButton *button, gpointer unused)
{
    const char *args[] = {"stop", NULL};
    mpv_command_async(player, 0, args);
}

static gboolean seek_media(GtkRange *range,
                           GtkScrollType scroll,
                           double value,
                           gpointer unused)
{
    if (!updating && active)
        mpv_set_property_async(
            player, 0, "time-pos", MPV_FORMAT_DOUBLE, &value);

    return FALSE;
}

static void change_volume(GtkRange *range, gpointer unused)
{
    if (updating)
        return;

    double value = gtk_range_get_value(range);

    mpv_set_property_async(
        player, 0, "volume", MPV_FORMAT_DOUBLE, &value);
}

static void fullscreen(GtkButton *button, gpointer unused)
{
    GdkWindow *surface = gtk_widget_get_window(window);

    if (gdk_window_get_state(surface) &
        GDK_WINDOW_STATE_FULLSCREEN)
        gtk_window_unfullscreen(GTK_WINDOW(window));
    else
        gtk_window_fullscreen(GTK_WINDOW(window));
}

static gboolean refresh(gpointer unused)
{
    if (!g_atomic_int_get(&alive))
        return G_SOURCE_REMOVE;

    for (;;) {
        mpv_event *event = mpv_wait_event(player, 0);

        if (event->event_id == MPV_EVENT_NONE)
            break;

        if (event->event_id == MPV_EVENT_START_FILE) {
            active = TRUE;
            gtk_widget_hide(welcome);
            gtk_label_set_text(GTK_LABEL(status), "Loading...");
        }

        if (event->event_id == MPV_EVENT_END_FILE) {
            active = FALSE;

            mpv_event_end_file *end = event->data;

            gtk_label_set_text(GTK_LABEL(message),
                end && end->error < 0 ?
                mpv_error_string(end->error) :
                "Open media");

            gtk_widget_show(welcome);
            gtk_label_set_text(GTK_LABEL(status), "Ready");
        }

        if (event->event_id == MPV_EVENT_COMMAND_REPLY &&
            event->reply_userdata == 1 &&
            event->error < 0) {

            gtk_label_set_text(GTK_LABEL(message),
                               mpv_error_string(event->error));
            gtk_widget_show(welcome);
        }
    }

    updating = TRUE;

    double duration = 0, position = 0, level = 100;
    int paused = 0;

    gtk_widget_set_sensitive(play, active);
    gtk_widget_set_sensitive(stop, active);
    gtk_widget_set_sensitive(seekbar, active);

    if (active) {
        mpv_get_property(player, "duration",
                         MPV_FORMAT_DOUBLE, &duration);

        mpv_get_property(player, "time-pos",
                         MPV_FORMAT_DOUBLE, &position);

        mpv_get_property(player, "pause",
                         MPV_FORMAT_FLAG, &paused);

        if (duration > 0) {
            gtk_range_set_range(GTK_RANGE(seekbar), 0, duration);
            gtk_range_set_value(GTK_RANGE(seekbar), position);
        }

        gtk_button_set_label(GTK_BUTTON(play),
                             paused ? "Play" : "Pause");

        gchar *text = g_strdup_printf(
            "%02d:%02d:%02d / %02d:%02d:%02d",
            (int)position / 3600,
            (int)position / 60 % 60,
            (int)position % 60,
            (int)duration / 3600,
            (int)duration / 60 % 60,
            (int)duration % 60);

        gtk_label_set_text(GTK_LABEL(status), text);
        g_free(text);
    }

    if (mpv_get_property(player, "volume",
                         MPV_FORMAT_DOUBLE, &level) >= 0)
        gtk_range_set_value(GTK_RANGE(volume), level);

    updating = FALSE;
    return G_SOURCE_CONTINUE;
}

static void close_window(GtkWidget *widget, gpointer unused)
{
    g_atomic_int_set(&alive, 0);
    gtk_main_quit();
}

static GtkWidget *button(const char *label,
                         GCallback callback)
{
    GtkWidget *widget = gtk_button_new_with_label(label);
    g_signal_connect(widget, "clicked", callback, NULL);
    return widget;
}

int main(int argc, char **argv)
{
    g_set_prgname("sable-player");
    gtk_init(&argc, &argv);
    setlocale(LC_NUMERIC, "C");

    player = mpv_create();

    if (!player)
        return 1;

    mpv_set_option_string(player, "terminal", "no");
    mpv_set_option_string(player, "input-terminal", "no");
    mpv_set_option_string(player, "vo", "libmpv");
    mpv_set_option_string(player, "idle", "yes");

    if (mpv_initialize(player) < 0) {
        mpv_terminate_destroy(player);
        return 1;
    }

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);

    gtk_window_set_title(GTK_WINDOW(window),
                         "Sable Media Player");

    gtk_window_set_default_size(
        GTK_WINDOW(window), 900, 520);

    GtkWidget *header = gtk_header_bar_new();

    gtk_header_bar_set_title(
        GTK_HEADER_BAR(header), "Sable Media Player");

    gtk_header_bar_set_show_close_button(
        GTK_HEADER_BAR(header), TRUE);

    gtk_header_bar_set_decoration_layout(
        GTK_HEADER_BAR(header), ":minimize,maximize,close");

    gtk_header_bar_pack_start(GTK_HEADER_BAR(header),
        button("Open File", G_CALLBACK(open_file)));

    gtk_header_bar_pack_start(GTK_HEADER_BAR(header),
        button("Open URL", G_CALLBACK(open_url)));

    gtk_window_set_titlebar(GTK_WINDOW(window), header);

    GtkWidget *layout = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_add(GTK_CONTAINER(window), layout);

    GtkWidget *overlay = gtk_overlay_new();
    area = gtk_gl_area_new();

    gtk_gl_area_set_auto_render(GTK_GL_AREA(area), FALSE);
    gtk_gl_area_set_use_es(GTK_GL_AREA(area), FALSE);

    gtk_container_add(GTK_CONTAINER(overlay), area);

    gtk_box_pack_start(GTK_BOX(layout),
                       overlay, TRUE, TRUE, 0);

    welcome = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);

    gtk_widget_set_halign(welcome, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(welcome, GTK_ALIGN_CENTER);

    message = gtk_label_new("Open media");

    gtk_box_pack_start(GTK_BOX(welcome),
                       message, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(welcome),
        button("Browse Files", G_CALLBACK(open_file)),
        FALSE, FALSE, 0);

    gtk_overlay_add_overlay(GTK_OVERLAY(overlay), welcome);

    GtkWidget *controls = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL, 8);

    gtk_container_set_border_width(GTK_CONTAINER(controls), 6);

    play = button("Play", G_CALLBACK(toggle_pause));
    stop = button("Stop", G_CALLBACK(stop_media));

    seekbar = gtk_scale_new_with_range(
        GTK_ORIENTATION_HORIZONTAL, 0, 1, 0.1);

    volume = gtk_scale_new_with_range(
        GTK_ORIENTATION_HORIZONTAL, 0, 100, 1);

    gtk_scale_set_draw_value(GTK_SCALE(seekbar), FALSE);
    gtk_scale_set_draw_value(GTK_SCALE(volume), FALSE);

    gtk_widget_set_size_request(volume, 75, -1);

    status = gtk_label_new("Ready");

    gtk_box_pack_start(GTK_BOX(controls), play, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(controls), stop, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(controls), seekbar, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(controls), status, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(controls), volume, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(controls),
        button("Fullscreen", G_CALLBACK(fullscreen)),
        FALSE, FALSE, 0);

    gtk_box_pack_end(GTK_BOX(layout), controls, FALSE, FALSE, 0);

    g_signal_connect(area, "realize",
        G_CALLBACK(realize), NULL);

    g_signal_connect(area, "unrealize",
        G_CALLBACK(unrealize), NULL);

    g_signal_connect(area, "render",
        G_CALLBACK(render), NULL);

    g_signal_connect(seekbar, "change-value",
        G_CALLBACK(seek_media), NULL);

    g_signal_connect(volume, "value-changed",
        G_CALLBACK(change_volume), NULL);

    g_signal_connect(window, "destroy",
        G_CALLBACK(close_window), NULL);

    GtkCssProvider *css = gtk_css_provider_new();

    gtk_css_provider_load_from_data(css,
        "window { background: #111017; color: #ddd4ee; }"
        "headerbar { background: #211a30; color: #ddd4ee;"
        " border: 1px solid #8060bd; }"
        "button { background-image: none;"
        " background-color: #211a2c; color: #ddd4ee;"
        " border: 1px solid #8060bd; border-radius: 5px; }"
        "button:hover { background-color: #423052; }"
        "scale highlight { background: #9875ce; }",
        -1, NULL);

    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(), GTK_STYLE_PROVIDER(css),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    g_object_unref(css);

    gtk_widget_show_all(window);

    guint timer = g_timeout_add(250, refresh, NULL);

    gtk_main();

    g_source_remove(timer);
    mpv_terminate_destroy(player);

    return 0;
}
