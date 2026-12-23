#include <gtk/gtk.h>
#include <gio/gio.h>
#include <string.h>

static GtkWidget *window, *view, *composer;
static GtkWidget *send_button, *stop_button, *new_button;
static GtkWidget *status;
static GtkTextBuffer *transcript;
static GtkTextMark *end_mark;

static GSubprocess *process = NULL;
static GDataInputStream *reader = NULL;
static GString *answer;

static gchar *session_id;
static gchar *bridge_path;

static gboolean stopped = FALSE;
static gboolean completed = FALSE;
static gboolean failed = FALSE;

static void append(const gchar *text, const gchar *tag)
{
    GtkTextIter end;

    gtk_text_buffer_get_end_iter(transcript, &end);

    if (tag)
        gtk_text_buffer_insert_with_tags_by_name(
            transcript, &end, text, -1, tag, NULL
        );
    else
        gtk_text_buffer_insert(transcript, &end, text, -1);

    gtk_text_buffer_get_end_iter(transcript, &end);
    gtk_text_buffer_move_mark(transcript, end_mark, &end);

    gtk_text_view_scroll_to_mark(
        GTK_TEXT_VIEW(view), end_mark, 0.0, FALSE, 0.0, 0.0
    );
}

static void busy(gboolean active)
{
    gtk_widget_set_sensitive(send_button, !active);
    gtk_widget_set_sensitive(new_button, !active);
    gtk_widget_set_sensitive(composer, !active);
    gtk_widget_set_sensitive(stop_button, active);
}

static void finished(GObject *object, GAsyncResult *result,
                     gpointer data)
{
    (void)data;

    GError *error = NULL;

    gboolean ok = g_subprocess_wait_check_finish(
        G_SUBPROCESS(object), result, &error
    );

    if (stopped)
        gtk_label_set_text(GTK_LABEL(status), "Generation stopped");
    else if (ok && completed && !failed)
        gtk_label_set_text(GTK_LABEL(status), "Qwen ready · Local inference");
    else
        gtk_label_set_text(GTK_LABEL(status), "Inference error");

    if (!ok && !stopped && !failed)
        append("\n[Inference process ended unexpectedly.]\n", "error");

    g_clear_error(&error);
    g_clear_object(&reader);
    g_clear_object(&process);

    append("\n\n", NULL);

    busy(FALSE);
    gtk_widget_grab_focus(composer);
}

static void read_next(void);

static void read_complete(GObject *object, GAsyncResult *result,
                          gpointer data)
{
    (void)data;

    GError *error = NULL;
    gsize length = 0;

    gchar *line = g_data_input_stream_read_line_finish(
        G_DATA_INPUT_STREAM(object),
        result, &length, &error
    );

    if (!line) {
        if (error && !stopped) {
            failed = TRUE;
            append(error->message, "error");
        }

        g_clear_error(&error);

        g_subprocess_wait_check_async(
            process, NULL, finished, NULL
        );

        return;
    }

    if (g_str_has_prefix(line, "T ") ||
        g_str_has_prefix(line, "E ")) {

        gsize decoded_length;
        guchar *decoded = g_base64_decode(
            line + 2, &decoded_length
        );

        gchar *text = g_strndup(
            (const gchar *)decoded, decoded_length
        );

        if (line[0] == 'T') {
            g_string_append(answer, text);
            append(text, NULL);
        } else {
            failed = TRUE;
            append("\n", NULL);
            append(text, "error");
        }

        g_free(text);
        g_free(decoded);

    } else if (g_strcmp0(line, "DONE") == 0) {
        completed = TRUE;
    }

    g_free(line);

    read_next();
}

static void read_next(void)
{
    g_data_input_stream_read_line_async(
        reader, G_PRIORITY_DEFAULT, NULL,
        read_complete, NULL
    );
}

static void input_written(GObject *object, GAsyncResult *result,
                          gpointer data)
{
    GError *error = NULL;

    g_output_stream_write_all_finish(
        G_OUTPUT_STREAM(object), result, NULL, &error
    );

    g_clear_error(&error);

    g_output_stream_close(
        G_OUTPUT_STREAM(object), NULL, NULL
    );

    g_free(data);
}

static void send_message(GtkWidget *widget, gpointer data)
{
    (void)widget;
    (void)data;

    if (process)
        return;

    GtkTextBuffer *buffer = gtk_text_view_get_buffer(
        GTK_TEXT_VIEW(composer)
    );

    GtkTextIter start, end;
    gtk_text_buffer_get_bounds(buffer, &start, &end);

    gchar *prompt = gtk_text_buffer_get_text(
        buffer, &start, &end, FALSE
    );

    g_strstrip(prompt);

    if (!*prompt) {
        g_free(prompt);
        return;
    }

    if (strlen(prompt) > 12000) {
        gtk_label_set_text(
            GTK_LABEL(status), "Message too long for initial context"
        );

        g_free(prompt);
        return;
    }

    GError *error = NULL;

    process = g_subprocess_new(
        G_SUBPROCESS_FLAGS_STDIN_PIPE |
        G_SUBPROCESS_FLAGS_STDOUT_PIPE |
        G_SUBPROCESS_FLAGS_STDERR_SILENCE,
        &error,
        "/usr/bin/python3", bridge_path, session_id, NULL
    );

    if (!process) {
        gtk_label_set_text(GTK_LABEL(status), error->message);
        g_clear_error(&error);
        g_free(prompt);
        return;
    }

    stopped = completed = failed = FALSE;
    g_string_truncate(answer, 0);

    gtk_text_buffer_set_text(buffer, "", -1);

    append("YOU\n", "user");
    append(prompt, NULL);
    append("\n\nQWEN\n", "qwen");

    busy(TRUE);

    gtk_label_set_text(
        GTK_LABEL(status), "Qwen is responding…"
    );

    reader = g_data_input_stream_new(
        g_subprocess_get_stdout_pipe(process)
    );

    read_next();

    g_output_stream_write_all_async(
        g_subprocess_get_stdin_pipe(process),
        prompt, strlen(prompt),
        G_PRIORITY_DEFAULT,
        NULL, input_written, prompt
    );
}

static void stop_generation(GtkWidget *widget, gpointer data)
{
    (void)widget;
    (void)data;

    if (process) {
        stopped = TRUE;
        g_subprocess_force_exit(process);
    }
}

static void new_chat(GtkWidget *widget, gpointer data)
{
    (void)widget;
    (void)data;

    if (process)
        return;

    g_free(session_id);
    session_id = g_uuid_string_random();

    g_string_truncate(answer, 0);

    gtk_text_buffer_set_text(transcript, "", -1);

    append("QWEN\n", "qwen");
    append("Hello! What shall we work on today?\n\n", NULL);

    gtk_label_set_text(
        GTK_LABEL(status), "New conversation · Local inference"
    );
}

static void copy_response(GtkWidget *widget, gpointer data)
{
    (void)widget;
    (void)data;

    gtk_clipboard_set_text(
        gtk_clipboard_get(GDK_SELECTION_CLIPBOARD),
        answer->str, -1
    );
}

static gboolean key_press(GtkWidget *widget, GdkEventKey *event,
                          gpointer data)
{
    (void)widget;
    (void)data;

    if ((event->state & GDK_CONTROL_MASK) &&
        (event->keyval == GDK_KEY_Return ||
         event->keyval == GDK_KEY_KP_Enter)) {

        send_message(NULL, NULL);
        return TRUE;
    }

    return FALSE;
}

static void close_window(GtkWidget *widget, gpointer data)
{
    (void)widget;
    (void)data;

    if (process)
        g_subprocess_force_exit(process);
}

static void activate(GtkApplication *app, gpointer data)
{
    (void)data;

    if (window) {
        gtk_window_present(GTK_WINDOW(window));
        return;
    }

    window = gtk_application_window_new(app);

    gtk_window_set_title(GTK_WINDOW(window), "Chattie");
    gtk_window_set_default_size(GTK_WINDOW(window), 800, 580);

    g_signal_connect(window, "destroy",
                     G_CALLBACK(close_window), NULL);

    GtkWidget *header = gtk_header_bar_new();

    gtk_header_bar_set_title(GTK_HEADER_BAR(header), "Chattie");

    gtk_header_bar_set_subtitle(
        GTK_HEADER_BAR(header),
        "Qwen · SableLinux · Local AI"
    );

    gtk_header_bar_set_show_close_button(
        GTK_HEADER_BAR(header), TRUE
    );

    gtk_window_set_titlebar(GTK_WINDOW(window), header);

    new_button = gtk_button_new_with_label("New Chat");

    gtk_header_bar_pack_start(
        GTK_HEADER_BAR(header), new_button
    );

    GtkWidget *copy = gtk_button_new_with_label("Copy Response");

    gtk_header_bar_pack_end(GTK_HEADER_BAR(header), copy);

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);

    gtk_container_set_border_width(GTK_CONTAINER(box), 12);

    gtk_container_add(GTK_CONTAINER(window), box);

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);

    gtk_box_pack_start(GTK_BOX(box), scroll, TRUE, TRUE, 0);

    view = gtk_text_view_new();

    gtk_text_view_set_editable(GTK_TEXT_VIEW(view), FALSE);
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(view), FALSE);
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(view), GTK_WRAP_WORD_CHAR);
    gtk_text_view_set_left_margin(GTK_TEXT_VIEW(view), 16);
    gtk_text_view_set_right_margin(GTK_TEXT_VIEW(view), 16);
    gtk_text_view_set_top_margin(GTK_TEXT_VIEW(view), 16);

    gtk_container_add(GTK_CONTAINER(scroll), view);

    transcript = gtk_text_view_get_buffer(GTK_TEXT_VIEW(view));

    gtk_text_buffer_create_tag(
        transcript, "qwen",
        "foreground", "#d5b7ff",
        "weight", PANGO_WEIGHT_BOLD, NULL
    );

    gtk_text_buffer_create_tag(
        transcript, "user",
        "foreground", "#9fc8ff",
        "weight", PANGO_WEIGHT_BOLD, NULL
    );

    gtk_text_buffer_create_tag(
        transcript, "error",
        "foreground", "#ff9999", NULL
    );

    GtkTextIter end;
    gtk_text_buffer_get_end_iter(transcript, &end);

    end_mark = gtk_text_buffer_create_mark(
        transcript, NULL, &end, FALSE
    );

    GtkWidget *input_scroll = gtk_scrolled_window_new(NULL, NULL);

    gtk_widget_set_size_request(input_scroll, -1, 90);

    gtk_box_pack_start(GTK_BOX(box), input_scroll, FALSE, TRUE, 0);

    composer = gtk_text_view_new();

    gtk_text_view_set_wrap_mode(
        GTK_TEXT_VIEW(composer), GTK_WRAP_WORD_CHAR
    );

    gtk_text_view_set_left_margin(GTK_TEXT_VIEW(composer), 12);
    gtk_text_view_set_right_margin(GTK_TEXT_VIEW(composer), 12);
    gtk_text_view_set_top_margin(GTK_TEXT_VIEW(composer), 10);

    gtk_container_add(GTK_CONTAINER(input_scroll), composer);

    GtkWidget *controls = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);

    gtk_box_pack_start(GTK_BOX(box), controls, FALSE, FALSE, 0);

    status = gtk_label_new("Qwen ready · Local inference");
    gtk_label_set_xalign(GTK_LABEL(status), 0.0);

    gtk_box_pack_start(GTK_BOX(controls), status, TRUE, TRUE, 0);

    stop_button = gtk_button_new_with_label("Stop");
    send_button = gtk_button_new_with_label("Send");

    gtk_widget_set_name(send_button, "send-button");

    gtk_box_pack_end(GTK_BOX(controls), send_button, FALSE, FALSE, 0);
    gtk_box_pack_end(GTK_BOX(controls), stop_button, FALSE, FALSE, 0);

    gtk_widget_set_tooltip_text(send_button, "Send · Ctrl+Enter");

    g_signal_connect(send_button, "clicked",
                     G_CALLBACK(send_message), NULL);

    g_signal_connect(stop_button, "clicked",
                     G_CALLBACK(stop_generation), NULL);

    g_signal_connect(new_button, "clicked",
                     G_CALLBACK(new_chat), NULL);

    g_signal_connect(copy, "clicked",
                     G_CALLBACK(copy_response), NULL);

    g_signal_connect(composer, "key-press-event",
                     G_CALLBACK(key_press), NULL);

    GtkCssProvider *css = gtk_css_provider_new();

    gtk_css_provider_load_from_data(css,
        "* { font-family: 'DejaVu Sans', sans-serif; font-size: 13px; }"
        "window { background-color: #191324; color: #e6d6fa; }"
        "headerbar { background-image: none; background-color: #30223f;"
        "color: #d5b7ff; border-bottom: 1px solid #8060bd; }"
        "textview, textview text { background-color: #21182f;"
        "color: #e6d6fa; }"
        "textview text selection { background-color: #755899;"
        "color: #ffffff; }"
        "scrolledwindow { border: 1px solid #59456f; border-radius: 7px; }"
        "button { background-image: none; background-color: #30223f;"
        "color: #e6d6fa; border: 1px solid #755899;"
        "border-radius: 6px; padding: 5px 12px; }"
        "button:hover { background-color: #50346e; }"
        "button:disabled { color: #786b8b; }"
        "#send-button { background-color: #65458a; }"
        "label { color: #d5b7ff; }",
        -1, NULL
    );

    gtk_style_context_add_provider_for_screen(
        gdk_screen_get_default(),
        GTK_STYLE_PROVIDER(css),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
    );

    g_object_unref(css);

    new_chat(NULL, NULL);

    gtk_widget_show_all(window);
    busy(FALSE);

    gtk_widget_grab_focus(composer);
}

int main(int argc, char **argv)
{
    gchar *executable = g_file_read_link("/proc/self/exe", NULL);

    if (!executable)
        return 1;

    gchar *base = g_path_get_dirname(executable);

    bridge_path = g_build_filename(base, "chat-bridge.py", NULL);

    g_free(base);
    g_free(executable);

    answer = g_string_new("");

    GtkApplication *app = gtk_application_new(
        "org.sablelinux.Chattie",
        G_APPLICATION_DEFAULT_FLAGS
    );

    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);

    int result = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);

    return result;
}
