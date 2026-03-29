#include<gtk/gtk.h>
#include<string.h>
#include<stdio.h>
#include"structures.h"

void ProgramStart(){
    gtk_init(NULL,NULL);
}

void ProgramEnd(){
    gtk_main_quit();
}

void MainStart(){
    gtk_main();
}



/*
--------- Gestion des fenetres ---------
*/


window* create_default_window() {
    window *win = (window*)malloc(sizeof(window));
    if (!win) { printf("\n Erreur d'allocation"); exit(0); }

    win->title = NULL;
    win->icon = NULL;
    win->back = NULL;

    win->resizable = TRUE;
    win->modal = FALSE;
    win->type_win = GTK_WINDOW_TOPLEVEL;
    win->default_size[0] = 100;//width
    win->default_size[1] = 100;// height
    win->request_size[0] = -1;
    win->request_size[1] = -1;

    win->opacity = 1;
    win->fullscreen = FALSE;
    win->keep_below = FALSE;
    win->win = gtk_window_new(win->type_win);
    win->drawing_area = NULL;
    win->css_provider = NULL;

    return win;
}
// cette fonction sert a creer et initialiser une structure window par defaut


static gboolean on_draw_event(GtkWidget *widget, cairo_t *cr, gpointer data) {
    GdkPixbuf *pixbuf = (GdkPixbuf *)data;
    GtkAllocation allocation;
    gtk_widget_get_allocation(widget, &allocation);
    int width = allocation.width;
    int height = allocation.height;

    GdkPixbuf *scaled = gdk_pixbuf_scale_simple(pixbuf, width, height, GDK_INTERP_BILINEAR);
    gdk_cairo_set_source_pixbuf(cr, scaled, 0, 0);
    cairo_paint(cr);
    g_object_unref(scaled);

    return TRUE;
}// cette fonction sert a afficher une image dans un widget



void set_Window_Title(window *wn_info,gchar *title){
    gtk_window_set_title(GTK_WINDOW(wn_info->win),title);
}

void set_Window_Width(window *wn_info,int width){
    wn_info->default_size[0] = width;
    gtk_window_set_default_size(GTK_WINDOW(wn_info->win),width,wn_info->default_size[1]);
}

void set_Window_Height(window *wn_info,int height){
    wn_info->default_size[1] = height;
    gtk_window_set_default_size(GTK_WINDOW(wn_info->win),wn_info->default_size[0],height);
}

void set_Window_Background_Image(window *wn_info, const gchar *image_path) {
    if (!wn_info || !wn_info->win) return;

    GError *error = NULL;
    GdkPixbuf *pixbuf = gdk_pixbuf_new_from_file(image_path, &error);
    if (!pixbuf) {
        g_printerr("Error loading image: %s\n", error->message);
        g_error_free(error);
        return;
    }
    // Create drawing area if it doesn't exist
    if (!wn_info->drawing_area) {
        wn_info->drawing_area = gtk_drawing_area_new();
        gtk_container_add(GTK_CONTAINER(wn_info->win), wn_info->drawing_area);
        gtk_widget_show_all(wn_info->drawing_area);
    }
    // Connect the draw signal
    g_signal_connect(wn_info->drawing_area, "draw", G_CALLBACK(on_draw_event), pixbuf);
}// cette fonction sert a appliquer une image de fond a une fenetre


void set_Window_Background_Color(window *wn_info, const gchar *color) {
    if (!wn_info || !wn_info->win) return;

    // Create CSS provider if it doesn't exist
    if (!wn_info->css_provider) {
        wn_info->css_provider = gtk_css_provider_new();
    }

    // Load CSS
    gchar css[256];
    snprintf(css, sizeof(css), "window { background: %s; }", color);
    gtk_css_provider_load_from_data(wn_info->css_provider, css, -1, NULL);

    // Apply CSS to the window
    GtkStyleContext *context = gtk_widget_get_style_context(wn_info->win);
    gtk_style_context_add_provider(context, GTK_STYLE_PROVIDER(wn_info->css_provider), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
}// cette fonction sert a appliquer une couleur de fond a une fenetre

void set_Window_Icon(window *wn_info, const gchar *icon_path){
    GdkPixbuf *pixbuf = gdk_pixbuf_new_from_file(icon_path, NULL);
    if (pixbuf) {
        gtk_window_set_icon(GTK_WINDOW(wn_info->win), pixbuf);
        g_object_unref(pixbuf);
    }
    gtk_window_set_icon_name(GTK_WINDOW(wn_info->win), icon_path);
    gtk_window_set_icon_from_file(GTK_WINDOW(wn_info->win), icon_path, NULL);

}// cette fonction sert a appliquer une icone a une fenetre

void set_Window_Type(window *wn_info, GtkWindowType type){
    wn_info->type_win = type;
    wn_info->win = gtk_window_new(wn_info->type_win);
}

void set_Window_Transparency(window *wn_info, double opacity){
    gtk_widget_set_opacity (GTK_WIDGET(wn_info->win),opacity);

}

void set_Window_Fullscreen(window *wn_info, gboolean fullscreen){
    wn_info->fullscreen = fullscreen;
    gtk_window_fullscreen(GTK_WINDOW(wn_info->win));
}

void set_Window_Modal(window *wn_info, gboolean modal){
    wn_info->modal = modal;
    gtk_window_set_modal (GTK_WINDOW(wn_info->win),wn_info->modal);

}

void set_Window_Resizable(window *wn_info, gboolean resizable){
    wn_info->resizable = resizable;
    gtk_window_set_resizable (GTK_WINDOW(wn_info->win),wn_info->resizable);
}



void Closing_Window(window *wn){
    g_signal_connect(wn->win,"destroy",G_CALLBACK(gtk_main_quit),NULL);
    
}

void DisplayWindow(window *wn_info){
    gtk_widget_show_all(wn_info->win);
}

/* ----------- End of window functions -----------*/


/* ---------- Gestion des header bars ----------*/

header_bar* create_default_HeaderBar(){
    header_bar *hdb = malloc(sizeof(header_bar));
    hdb->header_bar = gtk_header_bar_new();
    
    // Create a custom title label instead of using the default title
    hdb->title = "Test";
    GtkWidget *title_label = gtk_label_new("Test");
    gtk_header_bar_set_custom_title(GTK_HEADER_BAR(hdb->header_bar), title_label);
    
    hdb->sub_title = "test";
    hdb->close_button_show = FALSE;
    hdb->decoration_layout = NULL;
    return hdb;
}


void set_HeaderBar_Title(header_bar *hdb, gchar *title){
    hdb->title = title;
    // Get the custom title widget
    GtkWidget *title_widget = gtk_header_bar_get_custom_title(GTK_HEADER_BAR(hdb->header_bar));
    if (title_widget && GTK_IS_LABEL(title_widget)) {
        gtk_label_set_text(GTK_LABEL(title_widget), title);
    }
}

void set_HeaderBar_Title_Style(header_bar *hdb, const gchar *style)
{
    g_return_if_fail(GTK_IS_HEADER_BAR(hdb->header_bar));
    g_return_if_fail(style != NULL);
    
    GtkWidget *title_widget = gtk_header_bar_get_custom_title(GTK_HEADER_BAR(hdb->header_bar));
    if (!title_widget || !GTK_IS_LABEL(title_widget)) return;
    
    PangoAttrList *attrs = pango_attr_list_new();
    
    gchar **tokens = g_strsplit(style, " ", -1);
    
    for (gint i = 0; tokens[i] != NULL; i++) {
        if (g_strcmp0(tokens[i], "bold") == 0) {
            pango_attr_list_insert(attrs, pango_attr_weight_new(PANGO_WEIGHT_BOLD));
        } 
        else if (g_strcmp0(tokens[i], "italic") == 0) {
            pango_attr_list_insert(attrs, pango_attr_style_new(PANGO_STYLE_ITALIC));
        }
        else if (g_strcmp0(tokens[i], "underline") == 0) {
            pango_attr_list_insert(attrs, pango_attr_underline_new(PANGO_UNDERLINE_SINGLE));
        }
        else if (g_strcmp0(tokens[i], "none") == 0) {
            pango_attr_list_unref(attrs);
            gtk_label_set_attributes(GTK_LABEL(title_widget), NULL);
            g_strfreev(tokens);
            return;
        }
    }
    
    g_strfreev(tokens);
    
    if (pango_attr_list_get_attributes(attrs) != NULL) {
        gtk_label_set_attributes(GTK_LABEL(title_widget), attrs);
    }
    pango_attr_list_unref(attrs);
}



void Display_HeaderBar(header_bar *hdb){
    gtk_widget_show_all(hdb->header_bar);
}



void set_HeaderBar_Icon(header_bar *hdb, gchar *icon_path){
    gtk_window_set_icon_from_file(GTK_WINDOW(hdb->header_bar), icon_path, NULL);
}

void set_HeaderBar_Size(header_bar *hdb, int width, int height) {
    // Set the size request
    gtk_widget_set_size_request(hdb->header_bar, width, height);
    
    // Prevent the header bar from expanding to fill available space
    gtk_widget_set_hexpand(hdb->header_bar, FALSE);
    gtk_widget_set_vexpand(hdb->header_bar, FALSE);
    
    // Set alignment to ensure it doesn't stretch
    gtk_widget_set_halign(hdb->header_bar, GTK_ALIGN_START);
    gtk_widget_set_valign(hdb->header_bar, GTK_ALIGN_START);
}

/* ----------- End of header bar functions -----------*/



/* ----------- Gestion boutons -----------*/
button* create_default_button(){
    button *btn = malloc(sizeof(button));
    btn->label="default";
    btn->back=NULL;
    btn->signal=NULL;
    btn->mnemonic=NULL;
    //btn->icon_siz=NULL;
    btn->relief_type=GTK_RELIEF_NORMAL;
    btn->use_underline=FALSE;
    btn->image_position=GTK_POS_LEFT;
    btn->button_from_icon_name=NULL;
    btn->button = gtk_button_new_with_label(btn->label);
    return btn;
}

void set_Button_Label(button *btn,gchar *label){
    btn->label=label;
    gtk_button_set_label(GTK_BUTTON(btn->button),label);
}

void set_Button_Label_Style(button *btn, const gchar *style) {
    g_return_if_fail(GTK_IS_BUTTON(btn->button));
    g_return_if_fail(style != NULL);

    // Get the label widget from the button
    GtkWidget *label_widget = gtk_bin_get_child(GTK_BIN(btn->button));
    
    // Check if the child is a label (buttons can also contain images or other widgets)
    if (!label_widget || !GTK_IS_LABEL(label_widget)) return;

    PangoAttrList *attrs = pango_attr_list_new();
    gchar **tokens = g_strsplit(style, " ", -1);
    gboolean has_style = FALSE;

    for (gint i = 0; tokens[i] != NULL; i++) {
        if (g_strcmp0(tokens[i], "bold") == 0) {
            pango_attr_list_insert(attrs, pango_attr_weight_new(PANGO_WEIGHT_BOLD));
            has_style = TRUE;
        } 
        else if (g_strcmp0(tokens[i], "italic") == 0) {
            pango_attr_list_insert(attrs, pango_attr_style_new(PANGO_STYLE_ITALIC));
            has_style = TRUE;
        }
        else if (g_strcmp0(tokens[i], "underline") == 0) {
            pango_attr_list_insert(attrs, pango_attr_underline_new(PANGO_UNDERLINE_SINGLE));
            has_style = TRUE;
        }
        else if (g_strcmp0(tokens[i], "none") == 0) {
            pango_attr_list_unref(attrs);
            gtk_label_set_attributes(GTK_LABEL(label_widget), NULL);
            g_strfreev(tokens);
            return;
        }
    }

    g_strfreev(tokens);

    if (has_style) {
        gtk_label_set_attributes(GTK_LABEL(label_widget), attrs);
    }

    pango_attr_list_unref(attrs);
}



void set_Button_Background_Image(button *btn, const gchar *image_path){
    // Store the image path
    if (btn->back) g_free(btn->back);
    btn->back = g_strdup(image_path);
    
    // Create CSS provider
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[1024];
    
    // Create CSS with background image
    snprintf(css, sizeof(css), 
             "button { "
             "background-image: url('%s'); "
             "background-size: cover; "
             "background-repeat: no-repeat; "
             "background-position: center; "
             "}", 
             image_path);
    
    gtk_css_provider_load_from_data(css_provider, css, -1, NULL);
    
    // Apply CSS to the button
    GtkStyleContext *context = gtk_widget_get_style_context(btn->button);
    gtk_style_context_add_provider(context, 
                                   GTK_STYLE_PROVIDER(css_provider), 
                                   GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    
    g_object_unref(css_provider);
}

void set_Button_Background_Color(button *btn, const gchar *color) {
    if (!btn || !btn->button) return;

    // Store the color
    if (btn->back) g_free(btn->back);
    btn->back = g_strdup(color);

    // Build CSS string
    gchar *css = g_strdup_printf(
        "button { background-color: %s; }"
        "button:hover { background-color: %s; }",
        color,
        color  // You can customize hover color
    );

    // Create CSS provider
    GtkCssProvider *provider = gtk_css_provider_new();
    GError *error = NULL;
    
    if (!gtk_css_provider_load_from_data(provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
        g_free(css);
        g_object_unref(provider);
        return;
    }

    // Apply CSS to button's style context
    GtkStyleContext *context = gtk_widget_get_style_context(btn->button);
    gtk_style_context_add_provider(context,
                                   GTK_STYLE_PROVIDER(provider),
                                   GTK_STYLE_PROVIDER_PRIORITY_USER);

    g_free(css);
    gtk_button_set_relief(GTK_BUTTON(btn->button),GTK_RELIEF_NONE);
    g_object_unref(provider);
}

void set_Button_Size(button *btn, int width, int height) {
    if (!btn || !btn->button) return;
    
    // Set the size request
    gtk_widget_set_size_request(btn->button, width, height);
    
    // Prevent the button from expanding to fill available space
    gtk_widget_set_hexpand(btn->button, FALSE);
    gtk_widget_set_vexpand(btn->button, FALSE);
    
    // Set alignment to ensure it doesn't stretch
    gtk_widget_set_halign(btn->button, GTK_ALIGN_START);
    gtk_widget_set_valign(btn->button, GTK_ALIGN_START);
}

void set_Button_Signal(button *btn, const gchar *signal, void (*callback)(GtkWidget *widget, gpointer user_data)){
    g_signal_connect(btn->button, signal, G_CALLBACK(callback), NULL);
}

void set_Button_Signal_Data(button *btn, const gchar *signal, void (*callback)(GtkWidget *widget, gpointer user_data), gpointer user_data){
    g_signal_connect(btn->button, signal, G_CALLBACK(callback), user_data);
}

/* ------------ -End Button Functions- ------------*/


/* ------------- Gestion des Labels -------------*/
label* create_default_label(){
    label *lb = malloc(sizeof(label));
    lb->label=gtk_label_new("Default");
    lb->label_name="Default";
    return lb;
}


void set_Label_Text(label *lb,gchar *text){
    lb->label_name=text;
    gtk_label_set_text(GTK_LABEL(lb->label),text);
}

void set_Label_Text_Style(label *lb, const gchar *style){
    gtk_label_set_markup(GTK_LABEL(lb->label), style);
}

void set_Label_Size(label *lb, int width, int height) {
    if (!lb || !lb->label) return;
    
    // Set the size request
    gtk_widget_set_size_request(lb->label, width, height);
    
    // Prevent the label from expanding to fill available space
    gtk_widget_set_hexpand(lb->label, FALSE);
    gtk_widget_set_vexpand(lb->label, FALSE);
    
    // Set alignment to ensure it doesn't stretch
    gtk_widget_set_halign(lb->label, GTK_ALIGN_START);
    gtk_widget_set_valign(lb->label, GTK_ALIGN_START);
}

void set_Label_Color(label *lb, const gchar *color) {
    if (!lb || !lb->label) return;
    
    // Create CSS provider
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    // Create CSS for the label color
    snprintf(css, sizeof(css), 
             "label { color: %s; }", color);
    
    // Load CSS
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
        g_object_unref(css_provider);
        return;
    }
    
    // Apply CSS to the label
    GtkStyleContext *context = gtk_widget_get_style_context(lb->label);
    gtk_style_context_add_provider(context, 
                                   GTK_STYLE_PROVIDER(css_provider), 
                                   GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    
    g_object_unref(css_provider);
}

void Closing_Actual_Window(window *wn){
    g_signal_connect(wn->win, "delete-event", G_CALLBACK(on_child_delete), NULL);
}

void set_MenuButton_signal(menu_button *mnb, const gchar *signal, void (*callback)(GtkWidget *widget, gpointer user_data), gpointer user_data){
    g_signal_connect(mnb->menu_button, signal, G_CALLBACK(callback), user_data);
}

gboolean on_child_delete(GtkWidget *widget, GdkEvent *event, gpointer data) {
    gtk_widget_destroy(widget); // destroy only this window
    return TRUE; // prevent default handler (we handled it)
}

void set_Label_Background_Color(label *lb, const gchar *color){
    if (!lb || !lb->label) return;

    // Create CSS provider
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    // Create CSS for the label background color
    snprintf(css, sizeof(css), 
             "label { background-color: %s; }", color);
    
    // Load CSS
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
        g_object_unref(css_provider);
        return;
    }
    
    // Apply CSS to the label
    GtkStyleContext *context = gtk_widget_get_style_context(lb->label);
    gtk_style_context_add_provider(context, 
                                   GTK_STYLE_PROVIDER(css_provider), 
                                   GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    
    g_object_unref(css_provider);
}

void set_Label_Style(label *lb, const gchar *style) {
    if (!lb || !lb->label) return;
    
    PangoAttrList *attrs = pango_attr_list_new();
    
    if (g_strcmp0(style, "bold") == 0) {
        pango_attr_list_insert(attrs, pango_attr_weight_new(PANGO_WEIGHT_BOLD));
    }
    else if (g_strcmp0(style, "italic") == 0) {
        pango_attr_list_insert(attrs, pango_attr_style_new(PANGO_STYLE_ITALIC));
    }
    else if (g_strcmp0(style, "underline") == 0) {
        pango_attr_list_insert(attrs, pango_attr_underline_new(PANGO_UNDERLINE_SINGLE));
    }
    else if (g_strcmp0(style, "none") == 0) {
        pango_attr_list_unref(attrs);
        gtk_label_set_attributes(GTK_LABEL(lb->label), NULL);
        return;
    }
    
    gtk_label_set_attributes(GTK_LABEL(lb->label), attrs);
    pango_attr_list_unref(attrs);
}
void set_Label_Font_Family(label *lb, const gchar *font_family) {
    if (!lb || !lb->label) return;
    
    // Build CSS string
    gchar css[256];
    snprintf(css, sizeof(css), "label { font-family: '%s'; }", font_family);
    
    // Create and apply CSS provider
    GtkCssProvider *css_provider = gtk_css_provider_new();
    GError *error = NULL;
    
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(lb->label);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}


void set_Label_Position(label *lb, const gchar *position) {
    if (!lb || !lb->label) return;
    
    // Set alignment based on position string
    if (g_strcmp0(position, "left") == 0) {
        gtk_label_set_xalign(GTK_LABEL(lb->label), 0.0);
    }
    else if (g_strcmp0(position, "right") == 0) {
        gtk_label_set_xalign(GTK_LABEL(lb->label), 1.0);
    }
    else if (g_strcmp0(position, "center") == 0) {
        gtk_label_set_xalign(GTK_LABEL(lb->label), 0.5);
    }
    else if (g_strcmp0(position, "top") == 0) {
        gtk_label_set_yalign(GTK_LABEL(lb->label), 0.0);
    }
    else if (g_strcmp0(position, "bottom") == 0) {
        gtk_label_set_yalign(GTK_LABEL(lb->label), 1.0);
    }
    else if (g_strcmp0(position, "middle") == 0) {
        gtk_label_set_yalign(GTK_LABEL(lb->label), 0.5);
    }
}
/*---------- End of Labels ----------*/





/* ----------- Gestion Progress Bars -----------*/

progress_bar* create_default_progress() {
    progress_bar *pb = malloc(sizeof(progress_bar));
    if (!pb) {
        printf("\n Erreur d'allocation");
        exit(0);
    }
    
    pb->progress = gtk_progress_bar_new();
    pb->fraction = 0.0;
    pb->text = NULL;
    pb->pulse_text = NULL;
    pb->pulse = FALSE;
    pb->inverted = FALSE;
    pb->orientation = GTK_ORIENTATION_HORIZONTAL;
    pb->pulse_step = 0.1;
    pb->ellipsize = FALSE;
    pb->show_text = FALSE;
    
    return pb;
}

void set_ProgressBar_Size(progress_bar *pb, int width, int height) {
    if (!pb || !pb->progress) return;
    
    gtk_widget_set_size_request(pb->progress, width, height);
}

void set_ProgressBar_Fraction(progress_bar *pb, gdouble fraction) {
    if (!pb || !pb->progress) return;
    
    // Clamp fraction between 0.0 and 1.0
    if (fraction < 0.0) fraction = 0.0;
    if (fraction > 1.0) fraction = 1.0;
    
    pb->fraction = fraction;
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(pb->progress), fraction);
}

void set_ProgressBar_Text(progress_bar *pb, gchar *text) {
    if (!pb || !pb->progress) return;
    
    if (pb->text) g_free(pb->text);
    pb->text = g_strdup(text);
    gtk_progress_bar_set_text(GTK_PROGRESS_BAR(pb->progress), text);
}

void set_ProgressBar_Pulse_Text(progress_bar *pb, gchar *text) {
    if (!pb || !pb->progress) return;

    if (pb->pulse_text) g_free(pb->pulse_text);
    pb->pulse_text = g_strdup(text);

    gtk_progress_bar_set_text(GTK_PROGRESS_BAR(pb->progress), text);
    gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(pb->progress), TRUE);
}

void set_ProgressBar_Pulse(progress_bar *pb, gboolean pulse) {
    if (!pb || !pb->progress) return;
    
    pb->pulse = pulse;
    if (pulse) {
        gtk_progress_bar_pulse(GTK_PROGRESS_BAR(pb->progress));
    }
}

void set_ProgressBar_Inverted(progress_bar *pb, gboolean inverted) {
    if (!pb || !pb->progress) return;
    
    pb->inverted = inverted;
    gtk_progress_bar_set_inverted(GTK_PROGRESS_BAR(pb->progress), inverted);
}

void set_ProgressBar_Orientation(progress_bar *pb, GtkOrientation orientation) {
    if (!pb || !pb->progress) return;
    
    pb->orientation = orientation;
    gtk_orientable_set_orientation(GTK_ORIENTABLE(pb->progress), orientation);
}

void set_ProgressBar_Pulse_Step(progress_bar *pb, gdouble step) {
    if (!pb || !pb->progress) return;
    
    pb->pulse_step = step;
    gtk_progress_bar_set_pulse_step(GTK_PROGRESS_BAR(pb->progress), step);
}

void set_ProgressBar_Ellipsize(progress_bar *pb, gboolean ellipsize) {
    if (!pb || !pb->progress) return;
    
    pb->ellipsize = ellipsize;
    if (ellipsize) {
        gtk_progress_bar_set_ellipsize(GTK_PROGRESS_BAR(pb->progress), PANGO_ELLIPSIZE_END);
    } else {
        gtk_progress_bar_set_ellipsize(GTK_PROGRESS_BAR(pb->progress), PANGO_ELLIPSIZE_NONE);
    }
}

void set_ProgressBar_Show_Text(progress_bar *pb, gboolean show_text) {
    if (!pb || !pb->progress) return;
    
    pb->show_text = show_text;
    gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(pb->progress), show_text);
}

// Function to animate the progress bar
void set_ProgressBar_Animate(progress_bar *pb, gdouble target_fraction, guint duration_ms) {
    if (!pb || !pb->progress) return;
    
    // You can implement animation using g_timeout_add or gtk_widget_add_tick_callback
    // This is a simple version that sets the fraction directly
    set_ProgressBar_Fraction(pb, target_fraction);
}

// Function to continuously pulse the progress bar

static gboolean pulse_timeout_callback(gpointer data) {
    progress_bar *pb = (progress_bar*)data;
    if (pb && pb->pulse && pb->progress) {
        gtk_progress_bar_pulse(GTK_PROGRESS_BAR(pb->progress));
        return TRUE;
    }
    return FALSE;
}

void set_ProgressBar_Start_Pulsing(progress_bar *pb, guint interval_ms) {
    if (!pb || !pb->progress) return;
    
    pb->pulse = TRUE;
    if (pulse_timeout_id) {
        g_source_remove(pulse_timeout_id);
    }
    pulse_timeout_id = g_timeout_add(interval_ms, pulse_timeout_callback, pb);
}

void set_ProgressBar_Stop_Pulsing(progress_bar *pb) {
    if (!pb) return;
    
    pb->pulse = FALSE;
    if (pulse_timeout_id) {
        g_source_remove(pulse_timeout_id);
        pulse_timeout_id = 0;
    }
}

// Function to increment the progress bar by a step
void set_ProgressBar_Increment(progress_bar *pb, gdouble increment) {
    if (!pb || !pb->progress) return;
    
    gdouble new_fraction = pb->fraction + increment;
    set_ProgressBar_Fraction(pb, new_fraction);
}

/* ----------- Gestion Progress Bars -----------*/

// Structure to hold loading data
typedef struct {
    progress_bar *pb;
    int max_value;
    int current_value;
    guint timeout_id;
    void (*callback)(gdouble fraction, gpointer user_data);
    gpointer user_data;
} LoadingData;

static LoadingData *loading_data = NULL;

static gboolean loading_timeout_callback(gpointer data) {
    LoadingData *ld = (LoadingData*)data;
    
    if (!ld || !ld->pb || !ld->pb->progress) {
        return FALSE;
    }
    
    ld->current_value++;
    
    if (ld->current_value >= ld->max_value) {
        // Loading complete
        set_ProgressBar_Fraction(ld->pb, 1.0);
        set_ProgressBar_Text(ld->pb, "Complete!");
        
        if (ld->callback) {
            ld->callback(1.0, ld->user_data);
        }
        
        // Clean up
        if (ld->timeout_id) {
            g_source_remove(ld->timeout_id);
        }
        g_free(ld);
        loading_data = NULL;
        return FALSE;
    }
    
    // Update progress
    gdouble fraction = (gdouble)ld->current_value / ld->max_value;
    set_ProgressBar_Fraction(ld->pb, fraction);
    
    gchar *text = g_strdup_printf("Loading... %d%%", (int)(fraction * 100));
    set_ProgressBar_Text(ld->pb, text);
    g_free(text);
    
    if (ld->callback) {
        ld->callback(fraction, ld->user_data);
    }
    
    return TRUE;
}

void set_ProgressBar_Start_Loading(progress_bar *pb, int max_value, void (*callback)(gdouble fraction, gpointer user_data), gpointer user_data) {
    if (!pb || !pb->progress) return;
    
    // Stop any existing loading
    if (loading_data) {
        set_ProgressBar_Stop_Loading(pb);
    }
    
    // Initialize loading data
    loading_data = g_new0(LoadingData, 1);
    loading_data->pb = pb;
    loading_data->max_value = max_value;
    loading_data->current_value = 0;
    loading_data->callback = callback;
    loading_data->user_data = user_data;
    
    // Reset progress bar
    set_ProgressBar_Fraction(pb, 0.0);
    set_ProgressBar_Text(pb, "Starting...");
    set_ProgressBar_Show_Text(pb, TRUE);
    
    // Start timeout
    loading_data->timeout_id = g_timeout_add(50, loading_timeout_callback, loading_data);
}

void set_ProgressBar_Update_Progress(progress_bar *pb, int current_value, int max_value) {
    if (!pb || !pb->progress) return;
    
    gdouble fraction = (gdouble)current_value / max_value;
    if (fraction > 1.0) fraction = 1.0;
    if (fraction < 0.0) fraction = 0.0;
    
    set_ProgressBar_Fraction(pb, fraction);
    
    gchar *text = g_strdup_printf("%d%%", (int)(fraction * 100));
    set_ProgressBar_Text(pb, text);
    g_free(text);
}

void set_ProgressBar_Stop_Loading(progress_bar *pb) {
    if (loading_data) {
        if (loading_data->timeout_id) {
            g_source_remove(loading_data->timeout_id);
        }
        g_free(loading_data);
        loading_data = NULL;
    }
    
    if (pb && pb->progress) {
        set_ProgressBar_Text(pb, "Stopped");
    }
}
/*------------- End Progress Bar -------------*/



/*------------- Gestion des spinner -----------*/
spinner* create_default_spinner() {
    spinner *spin = malloc(sizeof(spinner));
    if (!spin) {
        printf("\n Erreur d'allocation");
        exit(0);
    }
    
    // Create horizontal box container
    spin->container = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    spin->spinner = gtk_spinner_new();
    spin->label = gtk_label_new("");
    spin->active = FALSE;
    spin->spinning = FALSE;
    spin->speed = 100;
    spin->text = NULL;
    
    // Pack spinner and label into container
    gtk_box_pack_start(GTK_BOX(spin->container), spin->spinner, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(spin->container), spin->label, FALSE, FALSE, 0);
    
    // Show all widgets
    gtk_widget_show_all(spin->container);
    
    return spin;
}

void set_Spinner_Text(spinner *spin, gchar *text) {
    if (!spin || !spin->label) return;
    
    if (spin->text) g_free(spin->text);
    spin->text = g_strdup(text);
    gtk_label_set_text(GTK_LABEL(spin->label), text);
}

void set_Spinner_Active(spinner *spin, gboolean active) {
    if (!spin || !spin->spinner) return;
    
    spin->active = active;
    if (active) {
        gtk_spinner_start(GTK_SPINNER(spin->spinner));
        spin->spinning = TRUE;
    } else {
        gtk_spinner_stop(GTK_SPINNER(spin->spinner));
        spin->spinning = FALSE;
    }
}

void set_Spinner_Spinning(spinner *spin, gboolean spinning) {
    if (!spin || !spin->spinner) return;
    
    spin->spinning = spinning;
    spin->active = spinning;
    if (spinning) {
        gtk_spinner_start(GTK_SPINNER(spin->spinner));
    } else {
        gtk_spinner_stop(GTK_SPINNER(spin->spinner));
    }
}

void set_Spinner_Speed(spinner *spin, gint speed) {
    if (!spin) return;
    
    spin->speed = speed;
    // Note: GTK spinner doesn't have direct speed control
    // This is kept for compatibility but has no effect
}

void set_Spinner_Size(spinner *spin, int width, int height){
    if (!spin || !spin->container) return;
    
    gtk_widget_set_size_request(spin->container, width, height);
}

GtkWidget* get_spinner_widget(spinner *spin) {
    return spin ? spin->container : NULL;
}
/*------------- End Spinner -------------*/

/*------------- Gestion Images -------------*/
/*------------- Gestion des Images -----------*/

image* create_default_image() {
    image *im = malloc(sizeof(image));
    if (!im) {
        printf("\n Erreur d'allocation");
        exit(0);
    }
    
    im->image = gtk_image_new();
    im->reqsize[0] = -1;
    im->reqsize[1] = -1;
    im->file_name = NULL;
    im->signal = NULL;
    im->animation_file = NULL;
    im->icon_name = NULL;
    im->icon_siz = GTK_ICON_SIZE_BUTTON;
    im->pixel_size = -1;
    
    return im;
}

void set_Image_Size(image *im, int width, int height) {
    if (!im || !im->image) return;
    
    im->reqsize[0] = width;
    im->reqsize[1] = height;
    
    // Method 1: Use CSS to force exact size
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    snprintf(css, sizeof(css), 
             "image { "
             "min-width: %dpx; "
             "max-width: %dpx; "
             "min-height: %dpx; "
             "max-height: %dpx; "
             "}", 
             width, width, height, height);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(im->image);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
    
    // Method 2: Also set size request as fallback
    gtk_widget_set_size_request(im->image, width, height);
    
    // Method 3: Prevent expansion
    gtk_widget_set_hexpand(im->image, FALSE);
    gtk_widget_set_vexpand(im->image, FALSE);
    
    // Method 4: Set alignment
    gtk_widget_set_halign(im->image, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(im->image, GTK_ALIGN_CENTER);
    
    // If an image is already loaded, rescale it
    if (im->file_name && im->file_name->info) {
        GError *error = NULL;
        GdkPixbuf *pixbuf = gdk_pixbuf_new_from_file(im->file_name->info, &error);
        
        if (pixbuf) {
            // Scale to exact size
            GdkPixbuf *scaled = gdk_pixbuf_scale_simple(pixbuf, width, height, GDK_INTERP_BILINEAR);
            gtk_image_set_from_pixbuf(GTK_IMAGE(im->image), scaled);
            g_object_unref(scaled);
            g_object_unref(pixbuf);
        }
    }
}
void set_Image_File_Name(image *im, gchar *file_name) {
    if (!im || !im->image) return;
    
    // Store file name
    if (im->file_name) {
        if (im->file_name->info) g_free(im->file_name->info);
        g_free(im->file_name);
    }
    
    im->file_name = malloc(sizeof(info));
    im->file_name->info = g_strdup(file_name);
    im->file_name->Idelem = 0;
    
    // Load image from file
    GError *error = NULL;
    GdkPixbuf *pixbuf = gdk_pixbuf_new_from_file(file_name, &error);
    
    if (pixbuf) {
        // Scale if size is specified
        if (im->reqsize[0] > 0 && im->reqsize[1] > 0) {
            GdkPixbuf *scaled = gdk_pixbuf_scale_simple(pixbuf, 
                                                        im->reqsize[0], 
                                                        im->reqsize[1], 
                                                        GDK_INTERP_BILINEAR);
            gtk_image_set_from_pixbuf(GTK_IMAGE(im->image), scaled);
            g_object_unref(scaled);
        } else {
            gtk_image_set_from_pixbuf(GTK_IMAGE(im->image), pixbuf);
        }
        g_object_unref(pixbuf);
    } else {
        g_printerr("Error loading image: %s\n", error->message);
        g_error_free(error);
    }
}

void set_Image_Signal(image *im, gchar *signal) {
    if (!im) return;
    
    if (im->signal) {
        if (im->signal->info) g_free(im->signal->info);
        g_free(im->signal);
    }
    
    im->signal = malloc(sizeof(info));
    im->signal->info = g_strdup(signal);
    im->signal->Idelem = 0;
}

void set_Image_Animation_File(image *im, gchar *file_name) {
    if (!im || !im->image) return;
    
    // Store animation file name
    if (im->animation_file) {
        if (im->animation_file->info) g_free(im->animation_file->info);
        g_free(im->animation_file);
    }
    
    im->animation_file = malloc(sizeof(info));
    im->animation_file->info = g_strdup(file_name);
    im->animation_file->Idelem = 0;
    
    // Load animation from file
    GError *error = NULL;
    GdkPixbufAnimation *animation = gdk_pixbuf_animation_new_from_file(file_name, &error);
    
    if (animation) {
        gtk_image_set_from_animation(GTK_IMAGE(im->image), animation);
        g_object_unref(animation);
    } else {
        g_printerr("Error loading animation: %s\n", error->message);
        g_error_free(error);
    }
}

void set_Image_Position(image *im, gchar *position) {
    if (!im || !im->image) return;
    
    // Set alignment based on position string
    if (g_strcmp0(position, "left") == 0) {
        gtk_widget_set_halign(im->image, GTK_ALIGN_START);
    }
    else if (g_strcmp0(position, "right") == 0) {
        gtk_widget_set_halign(im->image, GTK_ALIGN_END);
    }
    else if (g_strcmp0(position, "center") == 0) {
        gtk_widget_set_halign(im->image, GTK_ALIGN_CENTER);
    }
    else if (g_strcmp0(position, "top") == 0) {
        gtk_widget_set_valign(im->image, GTK_ALIGN_START);
    }
    else if (g_strcmp0(position, "bottom") == 0) {
        gtk_widget_set_valign(im->image, GTK_ALIGN_END);
    }
    else if (g_strcmp0(position, "middle") == 0) {
        gtk_widget_set_valign(im->image, GTK_ALIGN_CENTER);
    }
}

void set_Image_Border_Radius(image *im, gint radius) {
    if (!im || !im->image) return;
    
    // Apply border radius using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    snprintf(css, sizeof(css), 
             "image { border-radius: %dpx; }", radius);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(im->image);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void set_Image_Pixel_Size(image *im, gint size) {
    if (!im || !im->image) return;
    
    im->pixel_size = size;
    
    // This sets the icon size, which may override our size request
    // Only use if size is positive
    if (size > 0) {
        gtk_image_set_pixel_size(GTK_IMAGE(im->image), size);
    }
    
    // If we have a specific size request, don't let pixel_size override it
    if (im->reqsize[0] > 0 && im->reqsize[1] > 0) {
        // Rescale the image to the requested size
        if (im->file_name && im->file_name->info) {
            GError *error = NULL;
            GdkPixbuf *pixbuf = gdk_pixbuf_new_from_file(im->file_name->info, &error);
            
            if (pixbuf) {
                GdkPixbuf *scaled = gdk_pixbuf_scale_simple(pixbuf, 
                                                            im->reqsize[0], 
                                                            im->reqsize[1], 
                                                            GDK_INTERP_BILINEAR);
                gtk_image_set_from_pixbuf(GTK_IMAGE(im->image), scaled);
                g_object_unref(scaled);
                g_object_unref(pixbuf);
            }
        }
    }
}

void set_Image_Border_Width(image *im, gint width) {
    if (!im || !im->image) return;
    
    // Apply border width using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    snprintf(css, sizeof(css), 
             "image { border-width: %dpx; border-style: solid; }", width);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(im->image);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void set_Image_Border_Color(image *im, gchar *color) {
    if (!im || !im->image) return;
    
    // Apply border color using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    snprintf(css, sizeof(css), 
             "image { border-color: %s; }", color);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(im->image);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}
/*---------------- End Image Functions ----------------*/


/*----------------- Gestion radio buttons ----------------*/
/*------------- Gestion des Radio Buttons -----------*/

/*------------- Gestion des Radio Buttons -----------*/

// Global variable to track the first radio button for grouping
static GtkWidget *radio_button_group = NULL;

radio_button* create_default_radio_button() {
    radio_button *rdb = malloc(sizeof(radio_button));
    if (!rdb) {
        printf("\n Erreur d'allocation");
        exit(0);
    }
    
    // Create a new radio button
    if (radio_button_group == NULL) {
        // First radio button - creates the group
        rdb->radio_button = gtk_radio_button_new(NULL);
        radio_button_group = rdb->radio_button;
        rdb->main_rdb = TRUE;
    } else {
        // Subsequent radio buttons - join the existing group
        rdb->radio_button = gtk_radio_button_new_from_widget(GTK_RADIO_BUTTON(radio_button_group));
        rdb->main_rdb = FALSE;
    }
    
    rdb->label = NULL;
    rdb->label_with_mnemonic = NULL;
    rdb->mode = TRUE;  // Default: draw as normal toggle button
    
    return rdb;
}

// Alternative: Create radio button with specific group
radio_button* create_radio_button_with_group(radio_button *group_member) {
    radio_button *rdb = malloc(sizeof(radio_button));
    if (!rdb) {
        printf("\n Erreur d'allocation");
        exit(0);
    }
    
    if (group_member && group_member->radio_button) {
        // Create radio button that belongs to the same group
        rdb->radio_button = gtk_radio_button_new_from_widget(GTK_RADIO_BUTTON(group_member->radio_button));
        rdb->main_rdb = FALSE;
    } else {
        // Create new radio button as group leader
        rdb->radio_button = gtk_radio_button_new(NULL);
        radio_button_group = rdb->radio_button;
        rdb->main_rdb = TRUE;
    }
    
    rdb->label = NULL;
    rdb->label_with_mnemonic = NULL;
    rdb->mode = TRUE;
    
    return rdb;
}

void set_RadioButton_Background_Color(radio_button *rdb, const gchar *color){
    if (!rdb || !rdb->radio_button) return;

    // Create CSS provider
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    // Create CSS for the radio button background color
    snprintf(css, sizeof(css), 
             "radio { background-color: %s; }", color);
    
    // Load CSS
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
        g_object_unref(css_provider);
        return;
    }
    
    // Apply CSS to the radio button
    GtkStyleContext *context = gtk_widget_get_style_context(rdb->radio_button);
    gtk_style_context_add_provider(context, 
                                   GTK_STYLE_PROVIDER(css_provider), 
                                   GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    
    g_object_unref(css_provider);
}

void set_RadioButton_Color(radio_button *rdb, const gchar *color){
    if (!rdb || !rdb->radio_button) return;

    // Create CSS provider
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    // Create CSS for the radio button text color
    snprintf(css, sizeof(css), 
             "radio { color: %s; }", color);
    
    // Load CSS
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
        g_object_unref(css_provider);
        return;
    }
    
    // Apply CSS to the radio button
    GtkStyleContext *context = gtk_widget_get_style_context(rdb->radio_button);
    gtk_style_context_add_provider(context, 
                                   GTK_STYLE_PROVIDER(css_provider), 
                                   GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    
    g_object_unref(css_provider);
}

// Reset the radio button group (useful if you want multiple independent groups)
void reset_radio_button_group() {
    radio_button_group = NULL;
}

// Set radio button group manually
void set_RadioButton_Group(radio_button *rdb, GSList *group) {
    if (!rdb || !rdb->radio_button) return;
    
    gtk_radio_button_set_group(GTK_RADIO_BUTTON(rdb->radio_button), group);
    if (group && !radio_button_group) {
        radio_button_group = rdb->radio_button;
    }
}

void set_RadioButton_Size(radio_button *rdb, int width, int height) {
    if (!rdb || !rdb->radio_button) return;
    
    // Set size request
    gtk_widget_set_size_request(rdb->radio_button, width, height);
    
    // Prevent expansion
    gtk_widget_set_hexpand(rdb->radio_button, FALSE);
    gtk_widget_set_vexpand(rdb->radio_button, FALSE);
}

void set_RadioButton_Text(radio_button *rdb, gchar *text) {
    if (!rdb || !rdb->radio_button) return;
    
    // Store label text
    if (rdb->label) {
        if (rdb->label->info) g_free(rdb->label->info);
        g_free(rdb->label);
    }
    
    rdb->label = malloc(sizeof(info));
    rdb->label->info = g_strdup(text);
    rdb->label->Idelem = 0;
    
    // Set label on radio button
    gtk_button_set_label(GTK_BUTTON(rdb->radio_button), text);
}

void set_RadioButton_Mode(radio_button *rdb, gboolean mode) {
    if (!rdb || !rdb->radio_button) return;
    
    rdb->mode = mode;
    gtk_toggle_button_set_mode(GTK_TOGGLE_BUTTON(rdb->radio_button), mode);
}

void set_RadioButton_Main_RadioButton(radio_button *rdb, gboolean main_rdb) {
    if (!rdb || !rdb->radio_button) return;
    
    rdb->main_rdb = main_rdb;
    // This function is used to indicate if this is the main/parent radio button
    // In GTK, the first radio button in a group creates the group
    // Other radio buttons should be created with gtk_radio_button_new_from_widget()
}

void set_RadioButton_Position(radio_button *rdb, gchar *position) {
    if (!rdb || !rdb->radio_button) return;
    
    // Set alignment based on position string
    if (g_strcmp0(position, "left") == 0) {
        gtk_widget_set_halign(rdb->radio_button, GTK_ALIGN_START);
    }
    else if (g_strcmp0(position, "right") == 0) {
        gtk_widget_set_halign(rdb->radio_button, GTK_ALIGN_END);
    }
    else if (g_strcmp0(position, "center") == 0) {
        gtk_widget_set_halign(rdb->radio_button, GTK_ALIGN_CENTER);
    }
    else if (g_strcmp0(position, "top") == 0) {
        gtk_widget_set_valign(rdb->radio_button, GTK_ALIGN_START);
    }
    else if (g_strcmp0(position, "bottom") == 0) {
        gtk_widget_set_valign(rdb->radio_button, GTK_ALIGN_END);
    }
    else if (g_strcmp0(position, "middle") == 0) {
        gtk_widget_set_valign(rdb->radio_button, GTK_ALIGN_CENTER);
    }
}




// Set radio button active state
void set_RadioButton_Active(radio_button *rdb, gboolean active) {
    if (!rdb || !rdb->radio_button) return;
    
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(rdb->radio_button), active);
}

// Get radio button active state
gboolean get_RadioButton_Active(radio_button *rdb) {
    if (!rdb || !rdb->radio_button) return FALSE;
    
    return gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(rdb->radio_button));
}

// Connect signal to radio button
void set_RadioButton_Signal(radio_button *rdb, const gchar *signal, 
                            void (*callback)(GtkWidget *widget, gpointer user_data), 
                            gpointer user_data) {
    if (!rdb || !rdb->radio_button) return;
    
    g_signal_connect(rdb->radio_button, signal, G_CALLBACK(callback), user_data);
}
/*---------- End of radio button ----------*/


/*------------- Gestion des Check Buttons -----------*/

check_button* create_default_check_button() {
    check_button *chb = malloc(sizeof(check_button));
    if (!chb) {
        printf("\n Erreur d'allocation");
        exit(0);
    }
    
    // Create a new check button
    chb->checkbutton = gtk_check_button_new();
    chb->label = NULL;
    chb->label_with_mnemonic = NULL;
    chb->mode = TRUE;           // Default: draw as normal toggle button
    chb->active = FALSE;
    chb->inconsistent = FALSE;
    chb->draw_indicator = TRUE; // Default: show check indicator
    
    return chb;
}

void set_CheckButton_Text(check_button *chb, gchar *text) {
    if (!chb || !chb->checkbutton) return;
    
    // Store label text
    if (chb->label) {
        if (chb->label->info) g_free(chb->label->info);
        g_free(chb->label);
    }
    
    chb->label = malloc(sizeof(info));
    chb->label->info = g_strdup(text);
    chb->label->Idelem = 0;
    
    // Set label on check button
    gtk_button_set_label(GTK_BUTTON(chb->checkbutton), text);
}

void set_CheckButton_Size(check_button *chb, int width, int height) {
    if (!chb || !chb->checkbutton) return;
    
    // Set size request
    gtk_widget_set_size_request(chb->checkbutton, width, height);
    
    // Prevent expansion
    gtk_widget_set_hexpand(chb->checkbutton, FALSE);
    gtk_widget_set_vexpand(chb->checkbutton, FALSE);
}

void set_CheckButton_Position(check_button *chb, gchar *position) {
    if (!chb || !chb->checkbutton) return;
    
    // Set alignment based on position string
    if (g_strcmp0(position, "left") == 0) {
        gtk_widget_set_halign(chb->checkbutton, GTK_ALIGN_START);
    }
    else if (g_strcmp0(position, "right") == 0) {
        gtk_widget_set_halign(chb->checkbutton, GTK_ALIGN_END);
    }
    else if (g_strcmp0(position, "center") == 0) {
        gtk_widget_set_halign(chb->checkbutton, GTK_ALIGN_CENTER);
    }
    else if (g_strcmp0(position, "top") == 0) {
        gtk_widget_set_valign(chb->checkbutton, GTK_ALIGN_START);
    }
    else if (g_strcmp0(position, "bottom") == 0) {
        gtk_widget_set_valign(chb->checkbutton, GTK_ALIGN_END);
    }
    else if (g_strcmp0(position, "middle") == 0) {
        gtk_widget_set_valign(chb->checkbutton, GTK_ALIGN_CENTER);
    }
}

void set_CheckButton_Active(check_button *chb, gboolean active) {
    if (!chb || !chb->checkbutton) return;
    
    chb->active = active;
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(chb->checkbutton), active);
}

gboolean get_CheckButton_Active(check_button *chb) {
    if (!chb || !chb->checkbutton) return FALSE;
    
    chb->active = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(chb->checkbutton));
    return chb->active;
}

void set_CheckButton_Mode(check_button *chb, gboolean mode) {
    if (!chb || !chb->checkbutton) return;
    
    chb->mode = mode;
    gtk_toggle_button_set_mode(GTK_TOGGLE_BUTTON(chb->checkbutton), mode);
}

void set_CheckButton_Inconsistent(check_button *chb, gboolean inconsistent) {
    if (!chb || !chb->checkbutton) return;
    
    chb->inconsistent = inconsistent;
    gtk_toggle_button_set_inconsistent(GTK_TOGGLE_BUTTON(chb->checkbutton), inconsistent);
}

void set_CheckButton_Draw_Indicator(check_button *chb, gboolean draw_indicator) {
    if (!chb || !chb->checkbutton) return;
    
    chb->draw_indicator = draw_indicator;
    gtk_toggle_button_set_mode(GTK_TOGGLE_BUTTON(chb->checkbutton), draw_indicator);
}

void set_CheckButton_Signal(check_button *chb, const gchar *signal, 
                            void (*callback)(GtkWidget *widget, gpointer user_data), 
                            gpointer user_data) {
    if (!chb || !chb->checkbutton) return;
    
    g_signal_connect(chb->checkbutton, signal, G_CALLBACK(callback), user_data);
}

void set_CheckButton_Background_Color(check_button *chb, const gchar *color) {
    if (!chb || !chb->checkbutton) return;
    
    // Apply background color using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    snprintf(css, sizeof(css), 
             "checkbutton, checkbutton:hover { background-color: %s; }", color);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(chb->checkbutton);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void set_CheckButton_Color(check_button *chb, const gchar *color) {
    if (!chb || !chb->checkbutton) return;
    
    // Get the label widget from the check button
    GtkWidget *label_widget = gtk_bin_get_child(GTK_BIN(chb->checkbutton));
    
    if (label_widget && GTK_IS_LABEL(label_widget)) {
        // Apply text color using CSS
        GtkCssProvider *css_provider = gtk_css_provider_new();
        gchar css[256];
        
        snprintf(css, sizeof(css), 
                 "label { color: %s; }", color);
        
        GError *error = NULL;
        if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
            g_printerr("Error loading CSS: %s\n", error->message);
            g_error_free(error);
        } else {
            GtkStyleContext *context = gtk_widget_get_style_context(label_widget);
            gtk_style_context_add_provider(context,
                                           GTK_STYLE_PROVIDER(css_provider),
                                           GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
        }
        
        g_object_unref(css_provider);
    }
}

void set_CheckButton_Label_Style(check_button *chb, const gchar *style) {
    if (!chb || !chb->checkbutton) return;
    
    // Get the label widget from the check button
    GtkWidget *label_widget = gtk_bin_get_child(GTK_BIN(chb->checkbutton));
    
    if (!label_widget || !GTK_IS_LABEL(label_widget)) return;
    
    PangoAttrList *attrs = pango_attr_list_new();
    gchar **tokens = g_strsplit(style, " ", -1);
    gboolean has_style = FALSE;
    
    for (gint i = 0; tokens[i] != NULL; i++) {
        if (g_strcmp0(tokens[i], "bold") == 0) {
            pango_attr_list_insert(attrs, pango_attr_weight_new(PANGO_WEIGHT_BOLD));
            has_style = TRUE;
        } 
        else if (g_strcmp0(tokens[i], "italic") == 0) {
            pango_attr_list_insert(attrs, pango_attr_style_new(PANGO_STYLE_ITALIC));
            has_style = TRUE;
        }
        else if (g_strcmp0(tokens[i], "underline") == 0) {
            pango_attr_list_insert(attrs, pango_attr_underline_new(PANGO_UNDERLINE_SINGLE));
            has_style = TRUE;
        }
        else if (g_strcmp0(tokens[i], "none") == 0) {
            pango_attr_list_unref(attrs);
            gtk_label_set_attributes(GTK_LABEL(label_widget), NULL);
            g_strfreev(tokens);
            return;
        }
    }
    
    g_strfreev(tokens);
    
    if (has_style) {
        gtk_label_set_attributes(GTK_LABEL(label_widget), attrs);
    }
    
    pango_attr_list_unref(attrs);
}

void set_CheckButton_Font_Family(check_button *chb, const gchar *font_family) {
    if (!chb || !chb->checkbutton) return;
    
    // Get the label widget
    GtkWidget *label_widget = gtk_bin_get_child(GTK_BIN(chb->checkbutton));
    
    if (label_widget && GTK_IS_LABEL(label_widget)) {
        // Apply font family using CSS
        gchar css[256];
        snprintf(css, sizeof(css), "label { font-family: '%s'; }", font_family);
        
        GtkCssProvider *css_provider = gtk_css_provider_new();
        GError *error = NULL;
        
        if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
            g_printerr("Error loading CSS: %s\n", error->message);
            g_error_free(error);
        } else {
            GtkStyleContext *context = gtk_widget_get_style_context(label_widget);
            gtk_style_context_add_provider(context,
                                           GTK_STYLE_PROVIDER(css_provider),
                                           GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
        }
        
        g_object_unref(css_provider);
    }
}

void set_CheckButton_Toggle(check_button *chb) {
    if (!chb || !chb->checkbutton) return;
    
    gboolean current = get_CheckButton_Active(chb);
    set_CheckButton_Active(chb, !current);
}

// Function to group multiple check buttons (though they don't need grouping like radio buttons)
void set_CheckButton_Group_Signal(check_button *chb, GSList *group) {
    // This is a convenience function - check buttons don't require grouping
    // But you can use it to connect signals to a group of check buttons
    if (!chb || !chb->checkbutton) return;
    // Implementation can be added if needed
}
/*---------------- End Check Button Functions ----------------*/


/*----------------- Gestion Toggle Buttons ----------------*/
/*----------- Gestion Toggle Button ----------*/

toggle_button* create_default_toggle_button() {
    toggle_button *tgb = malloc(sizeof(toggle_button));
    if (!tgb) {
        printf("\n Erreur d'allocation");
        exit(0);
    }
    
    // Create a new toggle button
    tgb->toggle_button = gtk_toggle_button_new();
    tgb->label = NULL;
    tgb->label_with_mnemonic = NULL;
    tgb->mode = TRUE;           // Default: draw as normal toggle button
    tgb->inconsistent = FALSE;
    tgb->active = FALSE;
    
    return tgb;
}

void set_ToggleButton_Text(toggle_button *tgb, gchar *text) {
    if (!tgb || !tgb->toggle_button) return;
    
    // Store label text
    if (tgb->label) {
        if (tgb->label->info) g_free(tgb->label->info);
        g_free(tgb->label);
    }
    
    tgb->label = malloc(sizeof(info));
    tgb->label->info = g_strdup(text);
    tgb->label->Idelem = 0;
    
    // Set label on toggle button
    gtk_button_set_label(GTK_BUTTON(tgb->toggle_button), text);
}

void set_ToggleButton_Size(toggle_button *tgb, int width, int height) {
    if (!tgb || !tgb->toggle_button) return;
    
    // Set size request
    gtk_widget_set_size_request(tgb->toggle_button, width, height);
    
    // Prevent expansion
    gtk_widget_set_hexpand(tgb->toggle_button, FALSE);
    gtk_widget_set_vexpand(tgb->toggle_button, FALSE);
}

void set_ToggleButton_Position(toggle_button *tgb, gchar *position) {
    if (!tgb || !tgb->toggle_button) return;
    
    // Set alignment based on position string
    if (g_strcmp0(position, "left") == 0) {
        gtk_widget_set_halign(tgb->toggle_button, GTK_ALIGN_START);
    }
    else if (g_strcmp0(position, "right") == 0) {
        gtk_widget_set_halign(tgb->toggle_button, GTK_ALIGN_END);
    }
    else if (g_strcmp0(position, "center") == 0) {
        gtk_widget_set_halign(tgb->toggle_button, GTK_ALIGN_CENTER);
    }
    else if (g_strcmp0(position, "top") == 0) {
        gtk_widget_set_valign(tgb->toggle_button, GTK_ALIGN_START);
    }
    else if (g_strcmp0(position, "bottom") == 0) {
        gtk_widget_set_valign(tgb->toggle_button, GTK_ALIGN_END);
    }
    else if (g_strcmp0(position, "middle") == 0) {
        gtk_widget_set_valign(tgb->toggle_button, GTK_ALIGN_CENTER);
    }
}

void set_ToggleButton_Active(toggle_button *tgb, gboolean active) {
    if (!tgb || !tgb->toggle_button) return;
    
    tgb->active = active;
    gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(tgb->toggle_button), active);
}

gboolean get_ToggleButton_Active(toggle_button *tgb) {
    if (!tgb || !tgb->toggle_button) return FALSE;
    
    tgb->active = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(tgb->toggle_button));
    return tgb->active;
}

void set_ToggleButton_Mode(toggle_button *tgb, gboolean mode) {
    if (!tgb || !tgb->toggle_button) return;
    
    tgb->mode = mode;
    gtk_toggle_button_set_mode(GTK_TOGGLE_BUTTON(tgb->toggle_button), mode);
}

void set_ToggleButton_Inconsistent(toggle_button *tgb, gboolean inconsistent) {
    if (!tgb || !tgb->toggle_button) return;
    
    tgb->inconsistent = inconsistent;
    gtk_toggle_button_set_inconsistent(GTK_TOGGLE_BUTTON(tgb->toggle_button), inconsistent);
}

void set_ToggleButton_Signal(toggle_button *tgb, const gchar *signal, 
                             void (*callback)(GtkWidget *widget, gpointer user_data), 
                             gpointer user_data) {
    if (!tgb || !tgb->toggle_button) return;
    
    g_signal_connect(tgb->toggle_button, signal, G_CALLBACK(callback), user_data);
}

void set_ToggleButton_Background_Color(toggle_button *tgb, const gchar *color) {
    if (!tgb || !tgb->toggle_button) return;
    
    // Apply background color using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    snprintf(css, sizeof(css), 
             "togglebutton, togglebutton:hover { background-color: %s; }", color);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(tgb->toggle_button);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void set_ToggleButton_Color(toggle_button *tgb, const gchar *color) {
    if (!tgb || !tgb->toggle_button) return;
    
    // Get the label widget from the toggle button
    GtkWidget *label_widget = gtk_bin_get_child(GTK_BIN(tgb->toggle_button));
    
    if (label_widget && GTK_IS_LABEL(label_widget)) {
        // Apply text color using CSS
        GtkCssProvider *css_provider = gtk_css_provider_new();
        gchar css[256];
        
        snprintf(css, sizeof(css), 
                 "label { color: %s; }", color);
        
        GError *error = NULL;
        if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
            g_printerr("Error loading CSS: %s\n", error->message);
            g_error_free(error);
        } else {
            GtkStyleContext *context = gtk_widget_get_style_context(label_widget);
            gtk_style_context_add_provider(context,
                                           GTK_STYLE_PROVIDER(css_provider),
                                           GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
        }
        
        g_object_unref(css_provider);
    }
}

void set_ToggleButton_Label_Style(toggle_button *tgb, const gchar *style) {
    if (!tgb || !tgb->toggle_button) return;
    
    // Get the label widget from the toggle button
    GtkWidget *label_widget = gtk_bin_get_child(GTK_BIN(tgb->toggle_button));
    
    if (!label_widget || !GTK_IS_LABEL(label_widget)) return;
    
    PangoAttrList *attrs = pango_attr_list_new();
    gchar **tokens = g_strsplit(style, " ", -1);
    gboolean has_style = FALSE;
    
    for (gint i = 0; tokens[i] != NULL; i++) {
        if (g_strcmp0(tokens[i], "bold") == 0) {
            pango_attr_list_insert(attrs, pango_attr_weight_new(PANGO_WEIGHT_BOLD));
            has_style = TRUE;
        } 
        else if (g_strcmp0(tokens[i], "italic") == 0) {
            pango_attr_list_insert(attrs, pango_attr_style_new(PANGO_STYLE_ITALIC));
            has_style = TRUE;
        }
        else if (g_strcmp0(tokens[i], "underline") == 0) {
            pango_attr_list_insert(attrs, pango_attr_underline_new(PANGO_UNDERLINE_SINGLE));
            has_style = TRUE;
        }
        else if (g_strcmp0(tokens[i], "none") == 0) {
            pango_attr_list_unref(attrs);
            gtk_label_set_attributes(GTK_LABEL(label_widget), NULL);
            g_strfreev(tokens);
            return;
        }
    }
    
    g_strfreev(tokens);
    
    if (has_style) {
        gtk_label_set_attributes(GTK_LABEL(label_widget), attrs);
    }
    
    pango_attr_list_unref(attrs);
}

void set_ToggleButton_Font_Family(toggle_button *tgb, const gchar *font_family) {
    if (!tgb || !tgb->toggle_button) return;
    
    // Get the label widget
    GtkWidget *label_widget = gtk_bin_get_child(GTK_BIN(tgb->toggle_button));
    
    if (label_widget && GTK_IS_LABEL(label_widget)) {
        // Apply font family using CSS
        gchar css[256];
        snprintf(css, sizeof(css), "label { font-family: '%s'; }", font_family);
        
        GtkCssProvider *css_provider = gtk_css_provider_new();
        GError *error = NULL;
        
        if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
            g_printerr("Error loading CSS: %s\n", error->message);
            g_error_free(error);
        } else {
            GtkStyleContext *context = gtk_widget_get_style_context(label_widget);
            gtk_style_context_add_provider(context,
                                           GTK_STYLE_PROVIDER(css_provider),
                                           GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
        }
        
        g_object_unref(css_provider);
    }
}

void set_ToggleButton_Border_Width(toggle_button *tgb, gint width) {
    if (!tgb || !tgb->toggle_button) return;
    
    // Apply border width using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    snprintf(css, sizeof(css), 
             "togglebutton { border-width: %dpx; border-style: solid; }", width);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(tgb->toggle_button);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void set_ToggleButton_Border_Color(toggle_button *tgb, const gchar *color) {
    if (!tgb || !tgb->toggle_button) return;
    
    // Apply border color using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    snprintf(css, sizeof(css), 
             "togglebutton { border-color: %s; }", color);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(tgb->toggle_button);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void set_ToggleButton_Border_Radius(toggle_button *tgb, gint radius) {
    if (!tgb || !tgb->toggle_button) return;
    
    // Apply border radius using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    snprintf(css, sizeof(css), 
             "togglebutton { border-radius: %dpx; }", radius);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(tgb->toggle_button);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void set_ToggleButton_Active_Color(toggle_button *tgb, const gchar *color) {
    if (!tgb || !tgb->toggle_button) return;
    
    // Apply active state color using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[512];
    
    snprintf(css, sizeof(css), 
             "togglebutton:checked { background-color: %s; }", color);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(tgb->toggle_button);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    gtk_button_set_relief(GTK_BUTTON(tgb->toggle_button),GTK_RELIEF_NONE);
    g_object_unref(css_provider);
}

void set_ToggleButton_Inactive_Color(toggle_button *tgb, const gchar *color) {
    if (!tgb || !tgb->toggle_button) return;
    
    // Apply inactive state color using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[512];
    
    snprintf(css, sizeof(css), 
             "togglebutton { background-color: %s; }", color);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(tgb->toggle_button);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void toggle_ToggleButton(toggle_button *tgb) {
    if (!tgb || !tgb->toggle_button) return;
    
    gboolean current = get_ToggleButton_Active(tgb);
    set_ToggleButton_Active(tgb, !current);
}
/*---------- End of Toggle Button ----------*/


/*----------- Gestion Link Button -----------*/

link_button* create_default_link_button() {
    link_button *lnb = malloc(sizeof(link_button));
    if (!lnb) {
        printf("\n Erreur d'allocation");
        exit(0);
    }
    
    // Create a new link button with empty URI
    lnb->link_button = gtk_link_button_new("");
    lnb->label = NULL;
    lnb->url = NULL;
    lnb->visited = FALSE;
    lnb->color = NULL;
    lnb->visited_color = NULL;
    lnb->underline = TRUE;
    
    return lnb;
}

void set_LinkButton_Text(link_button *lnb, gchar *text) {
    if (!lnb || !lnb->link_button) return;
    
    // Store label text
    if (lnb->label) {
        if (lnb->label->info) g_free(lnb->label->info);
        g_free(lnb->label);
    }
    
    lnb->label = malloc(sizeof(info));
    lnb->label->info = g_strdup(text);
    lnb->label->Idelem = 0;
    
    // Set label on link button
    gtk_button_set_label(GTK_BUTTON(lnb->link_button), text);
}

void set_LinkButton_Url(link_button *lnb, gchar *url) {
    if (!lnb || !lnb->link_button) return;
    
    // Store URL
    if (lnb->url) {
        if (lnb->url->info) g_free(lnb->url->info);
        g_free(lnb->url);
    }
    
    lnb->url = malloc(sizeof(info));
    lnb->url->info = g_strdup(url);
    lnb->url->Idelem = 0;
    
    // Set URI on link button
    gtk_link_button_set_uri(GTK_LINK_BUTTON(lnb->link_button), url);
}

void set_LinkButton_Size(link_button *lnb, int width, int height) {
    if (!lnb || !lnb->link_button) return;
    
    // Set size request
    gtk_widget_set_size_request(lnb->link_button, width, height);
    
    // Prevent expansion
    gtk_widget_set_hexpand(lnb->link_button, FALSE);
    gtk_widget_set_vexpand(lnb->link_button, FALSE);
}

void set_LinkButton_Position(link_button *lnb, gchar *position) {
    if (!lnb || !lnb->link_button) return;
    
    // Set alignment based on position string
    if (g_strcmp0(position, "left") == 0) {
        gtk_widget_set_halign(lnb->link_button, GTK_ALIGN_START);
    }
    else if (g_strcmp0(position, "right") == 0) {
        gtk_widget_set_halign(lnb->link_button, GTK_ALIGN_END);
    }
    else if (g_strcmp0(position, "center") == 0) {
        gtk_widget_set_halign(lnb->link_button, GTK_ALIGN_CENTER);
    }
    else if (g_strcmp0(position, "top") == 0) {
        gtk_widget_set_valign(lnb->link_button, GTK_ALIGN_START);
    }
    else if (g_strcmp0(position, "bottom") == 0) {
        gtk_widget_set_valign(lnb->link_button, GTK_ALIGN_END);
    }
    else if (g_strcmp0(position, "middle") == 0) {
        gtk_widget_set_valign(lnb->link_button, GTK_ALIGN_CENTER);
    }
}

void set_LinkButton_Visited(link_button *lnb, gboolean visited) {
    if (!lnb || !lnb->link_button) return;
    
    lnb->visited = visited;
    gtk_link_button_set_visited(GTK_LINK_BUTTON(lnb->link_button), visited);
}

gboolean get_LinkButton_Visited(link_button *lnb) {
    if (!lnb || !lnb->link_button) return FALSE;
    
    lnb->visited = gtk_link_button_get_visited(GTK_LINK_BUTTON(lnb->link_button));
    return lnb->visited;
}

void set_LinkButton_Color(link_button *lnb, const gchar *color) {
    if (!lnb || !lnb->link_button) return;
    
    if (lnb->color) g_free(lnb->color);
    lnb->color = g_strdup(color);
    
    // Apply link color using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[512];
    
    snprintf(css, sizeof(css), 
             "linkbutton, linkbutton:hover { color: %s; }", color);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(lnb->link_button);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void set_LinkButton_Visited_Color(link_button *lnb, const gchar *color) {
    if (!lnb || !lnb->link_button) return;
    
    if (lnb->visited_color) g_free(lnb->visited_color);
    lnb->visited_color = g_strdup(color);
    
    // Apply visited link color using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[512];
    
    snprintf(css, sizeof(css), 
             "linkbutton:visited { color: %s; }", color);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(lnb->link_button);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void set_LinkButton_Underline(link_button *lnb, gboolean underline) {
    if (!lnb || !lnb->link_button) return;
    
    lnb->underline = underline;
    
    // Apply underline style using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    if (underline) {
        snprintf(css, sizeof(css), 
                 "linkbutton { text-decoration: underline; }");
    } else {
        snprintf(css, sizeof(css), 
                 "linkbutton { text-decoration: none; }");
    }
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(lnb->link_button);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void set_LinkButton_Signal(link_button *lnb, const gchar *signal, 
                           void (*callback)(GtkWidget *widget, gpointer user_data), 
                           gpointer user_data) {
    if (!lnb || !lnb->link_button) return;
    
    g_signal_connect(lnb->link_button, signal, G_CALLBACK(callback), user_data);
}

void set_LinkButton_Background_Color(link_button *lnb, const gchar *color) {
    if (!lnb || !lnb->link_button) return;
    
    // Apply background color using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    snprintf(css, sizeof(css), 
             "linkbutton, linkbutton:hover { background-color: %s; }", color);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(lnb->link_button);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void set_LinkButton_Font_Family(link_button *lnb, const gchar *font_family) {
    if (!lnb || !lnb->link_button) return;
    
    // Get the label widget
    GtkWidget *label_widget = gtk_bin_get_child(GTK_BIN(lnb->link_button));
    
    if (label_widget && GTK_IS_LABEL(label_widget)) {
        // Apply font family using CSS
        gchar css[256];
        snprintf(css, sizeof(css), "label { font-family: '%s'; }", font_family);
        
        GtkCssProvider *css_provider = gtk_css_provider_new();
        GError *error = NULL;
        
        if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
            g_printerr("Error loading CSS: %s\n", error->message);
            g_error_free(error);
        } else {
            GtkStyleContext *context = gtk_widget_get_style_context(label_widget);
            gtk_style_context_add_provider(context,
                                           GTK_STYLE_PROVIDER(css_provider),
                                           GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
        }
        
        g_object_unref(css_provider);
    }
}

void set_LinkButton_Label_Style(link_button *lnb, const gchar *style) {
    if (!lnb || !lnb->link_button) return;
    
    // Get the label widget
    GtkWidget *label_widget = gtk_bin_get_child(GTK_BIN(lnb->link_button));
    
    if (!label_widget || !GTK_IS_LABEL(label_widget)) return;
    
    PangoAttrList *attrs = pango_attr_list_new();
    gchar **tokens = g_strsplit(style, " ", -1);
    gboolean has_style = FALSE;
    
    for (gint i = 0; tokens[i] != NULL; i++) {
        if (g_strcmp0(tokens[i], "bold") == 0) {
            pango_attr_list_insert(attrs, pango_attr_weight_new(PANGO_WEIGHT_BOLD));
            has_style = TRUE;
        } 
        else if (g_strcmp0(tokens[i], "italic") == 0) {
            pango_attr_list_insert(attrs, pango_attr_style_new(PANGO_STYLE_ITALIC));
            has_style = TRUE;
        }
        else if (g_strcmp0(tokens[i], "underline") == 0) {
            pango_attr_list_insert(attrs, pango_attr_underline_new(PANGO_UNDERLINE_SINGLE));
            has_style = TRUE;
        }
        else if (g_strcmp0(tokens[i], "none") == 0) {
            pango_attr_list_unref(attrs);
            gtk_label_set_attributes(GTK_LABEL(label_widget), NULL);
            g_strfreev(tokens);
            return;
        }
    }
    
    g_strfreev(tokens);
    
    if (has_style) {
        gtk_label_set_attributes(GTK_LABEL(label_widget), attrs);
    }
    
    pango_attr_list_unref(attrs);
}

void set_LinkButton_Border_Width(link_button *lnb, gint width) {
    if (!lnb || !lnb->link_button) return;
    
    // Apply border width using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    snprintf(css, sizeof(css), 
             "linkbutton { border-width: %dpx; border-style: solid; }", width);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(lnb->link_button);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void set_LinkButton_Border_Color(link_button *lnb, const gchar *color) {
    if (!lnb || !lnb->link_button) return;
    
    // Apply border color using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    snprintf(css, sizeof(css), 
             "linkbutton { border-color: %s; }", color);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(lnb->link_button);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void set_LinkButton_Border_Radius(link_button *lnb, gint radius) {
    if (!lnb || !lnb->link_button) return;
    
    // Apply border radius using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    snprintf(css, sizeof(css), 
             "linkbutton { border-radius: %dpx; }", radius);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(lnb->link_button);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void set_LinkButton_Cursor(link_button *lnb, const gchar *cursor_type) {
    if (!lnb || !lnb->link_button) return;
    
    // Apply cursor style using CSS
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    snprintf(css, sizeof(css), 
             "linkbutton { cursor: %s; }", cursor_type);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(lnb->link_button);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void open_LinkButton_Url(link_button *lnb) {
    if (!lnb || !lnb->link_button) return;
    
    const gchar *url = gtk_link_button_get_uri(GTK_LINK_BUTTON(lnb->link_button));
    if (url && g_strcmp0(url, "") != 0) {
        printf("Opening URL: %s\n", url);
        
        // Method 1: Using GAppInfo (recommended)
        GError *error = NULL;
        gboolean success = g_app_info_launch_default_for_uri(url, NULL, &error);
        
        if (!success) {
            g_printerr("Error opening URL with GAppInfo: %s\n", error->message);
            g_error_free(error);
            
            // Method 2: Fallback to xdg-open command
            gchar *command = g_strdup_printf("xdg-open \"%s\" &", url);
            int result = system(command);
            if (result != 0) {
                g_printerr("Error opening URL with xdg-open (exit code: %d)\n", result);
            }
            g_free(command);
        } else {
            // Mark as visited on successful open
            set_LinkButton_Visited(lnb, TRUE);
        }
    }
}
/*----------- End of Link Button ----------*/



/*----------- Gestion Menu Button Functions ----------*/

/*----------- Gestion Menu Button -----------*/

menu_button* create_default_menu_button() {
    menu_button *mnb = malloc(sizeof(menu_button));
    if (!mnb) {
        printf("\n Erreur d'allocation");
        exit(0);
    }
    
    // Create a new menu button
    mnb->menu_button = gtk_menu_button_new();
    mnb->popup_menu = NULL;
    mnb->popover = NULL;
    mnb->direction = GTK_ARROW_DOWN;
    mnb->align_widget = NULL;
    mnb->label = NULL;
    mnb->icon_name = NULL;
    mnb->image = NULL;
    mnb->use_popover = FALSE;
    
    return mnb;
}

void set_MenuButton_Label(menu_button *mnb, gchar *label) {
    if (!mnb || !mnb->menu_button) return;
    
    if (mnb->label) g_free(mnb->label);
    mnb->label = g_strdup(label);
    
    // Create a label widget
    GtkWidget *label_widget = gtk_label_new(label);
    gtk_widget_show(label_widget);
    
    // Add to button
    gtk_container_add(GTK_CONTAINER(mnb->menu_button), label_widget);
}

void set_MenuButton_Icon(menu_button *mnb, gchar *icon_name) {
    if (!mnb || !mnb->menu_button) return;
    
    if (mnb->icon_name) g_free(mnb->icon_name);
    mnb->icon_name = g_strdup(icon_name);
    
    // Clear any existing child
    GtkWidget *child = gtk_bin_get_child(GTK_BIN(mnb->menu_button));
    if (child) {
        gtk_container_remove(GTK_CONTAINER(mnb->menu_button), child);
    }
    
    // Create image from icon name
    mnb->image = gtk_image_new_from_icon_name(icon_name, GTK_ICON_SIZE_BUTTON);
    gtk_widget_show(mnb->image);
    gtk_container_add(GTK_CONTAINER(mnb->menu_button), mnb->image);
}

void set_MenuButton_Size(menu_button *mnb, int width, int height) {
    if (!mnb || !mnb->menu_button) return;
    
    gtk_widget_set_size_request(mnb->menu_button, width, height);
    gtk_widget_set_hexpand(mnb->menu_button, FALSE);
    gtk_widget_set_vexpand(mnb->menu_button, FALSE);
}

void set_MenuButton_Position(menu_button *mnb, gchar *position) {
    if (!mnb || !mnb->menu_button) return;
    
    if (g_strcmp0(position, "left") == 0) {
        gtk_widget_set_halign(mnb->menu_button, GTK_ALIGN_START);
    }
    else if (g_strcmp0(position, "right") == 0) {
        gtk_widget_set_halign(mnb->menu_button, GTK_ALIGN_END);
    }
    else if (g_strcmp0(position, "center") == 0) {
        gtk_widget_set_halign(mnb->menu_button, GTK_ALIGN_CENTER);
    }
    else if (g_strcmp0(position, "top") == 0) {
        gtk_widget_set_valign(mnb->menu_button, GTK_ALIGN_START);
    }
    else if (g_strcmp0(position, "bottom") == 0) {
        gtk_widget_set_valign(mnb->menu_button, GTK_ALIGN_END);
    }
    else if (g_strcmp0(position, "middle") == 0) {
        gtk_widget_set_valign(mnb->menu_button, GTK_ALIGN_CENTER);
    }
}

void set_MenuButton_Direction(menu_button *mnb, GtkArrowType direction) {
    if (!mnb || !mnb->menu_button) return;
    
    mnb->direction = direction;
    gtk_menu_button_set_direction(GTK_MENU_BUTTON(mnb->menu_button), direction);
}

void set_MenuButton_AlignWidget(menu_button *mnb, GtkWidget *widget) {
    if (!mnb || !mnb->menu_button) return;
    
    mnb->align_widget = widget;
    gtk_menu_button_set_align_widget(GTK_MENU_BUTTON(mnb->menu_button), widget);
}

void set_MenuButton_Popup_Menu(menu_button *mnb, GtkWidget *menu) {
    if (!mnb || !mnb->menu_button) return;
    
    mnb->popup_menu = menu;
    mnb->use_popover = FALSE;
    gtk_menu_button_set_popup(GTK_MENU_BUTTON(mnb->menu_button), menu);
}

void set_MenuButton_Popover(menu_button *mnb, GtkWidget *popover) {
    if (!mnb || !mnb->menu_button) return;
    
    mnb->popover = popover;
    mnb->use_popover = TRUE;
    gtk_menu_button_set_popover(GTK_MENU_BUTTON(mnb->menu_button), popover);
}

// Helper function to create a simple menu
GtkWidget* create_simple_menu() {
    GtkWidget *menu = gtk_menu_new();
    return menu;
}

void add_MenuItem_To_Menu(menu_button *mnb, const gchar *label, 
                          void (*callback)(GtkWidget *widget, gpointer user_data), 
                          gpointer user_data) {
    if (!mnb) return;
    
    // Create menu if it doesn't exist
    if (!mnb->popup_menu) {
        mnb->popup_menu = gtk_menu_new();
    }
    
    GtkWidget *menu_item = gtk_menu_item_new_with_label(label);
    g_signal_connect(menu_item, "activate", G_CALLBACK(callback), user_data);
    gtk_menu_shell_append(GTK_MENU_SHELL(mnb->popup_menu), menu_item);
    gtk_widget_show(menu_item);
    
    set_MenuButton_Popup_Menu(mnb, mnb->popup_menu);
}

void add_MenuItem_With_Icon(menu_button *mnb, const gchar *label, const gchar *icon_name,
                            void (*callback)(GtkWidget *widget, gpointer user_data), 
                            gpointer user_data) {
    if (!mnb) return;
    
    // Create menu if it doesn't exist
    if (!mnb->popup_menu) {
        mnb->popup_menu = gtk_menu_new();
    }
    
    GtkWidget *menu_item = gtk_menu_item_new();
    GtkWidget *hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    GtkWidget *icon = gtk_image_new_from_icon_name(icon_name, GTK_ICON_SIZE_MENU);
    GtkWidget *label_widget = gtk_label_new(label);
    
    gtk_box_pack_start(GTK_BOX(hbox), icon, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), label_widget, FALSE, FALSE, 0);
    gtk_widget_show_all(hbox);
    gtk_container_add(GTK_CONTAINER(menu_item), hbox);
    
    g_signal_connect(menu_item, "activate", G_CALLBACK(callback), user_data);
    gtk_menu_shell_append(GTK_MENU_SHELL(mnb->popup_menu), menu_item);
    gtk_widget_show(menu_item);
    
    set_MenuButton_Popup_Menu(mnb, mnb->popup_menu);
}

void add_CheckMenuItem_To_Menu(menu_button *mnb, const gchar *label, gboolean active,
                               void (*callback)(GtkWidget *widget, gpointer user_data), 
                               gpointer user_data) {
    if (!mnb) return;
    
    // Create menu if it doesn't exist
    if (!mnb->popup_menu) {
        mnb->popup_menu = gtk_menu_new();
    }
    
    GtkWidget *menu_item = gtk_check_menu_item_new_with_label(label);
    gtk_check_menu_item_set_active(GTK_CHECK_MENU_ITEM(menu_item), active);
    g_signal_connect(menu_item, "toggled", G_CALLBACK(callback), user_data);
    gtk_menu_shell_append(GTK_MENU_SHELL(mnb->popup_menu), menu_item);
    gtk_widget_show(menu_item);
    
    set_MenuButton_Popup_Menu(mnb, mnb->popup_menu);
}

void add_RadioMenuItem_To_Menu(menu_button *mnb, const gchar *label, GSList **group,
                               void (*callback)(GtkWidget *widget, gpointer user_data), 
                               gpointer user_data) {
    if (!mnb) return;
    
    // Create menu if it doesn't exist
    if (!mnb->popup_menu) {
        mnb->popup_menu = gtk_menu_new();
    }
    
    GtkWidget *menu_item = gtk_radio_menu_item_new_with_label(*group, label);
    *group = gtk_radio_menu_item_get_group(GTK_RADIO_MENU_ITEM(menu_item));
    g_signal_connect(menu_item, "toggled", G_CALLBACK(callback), user_data);
    gtk_menu_shell_append(GTK_MENU_SHELL(mnb->popup_menu), menu_item);
    gtk_widget_show(menu_item);
    
    set_MenuButton_Popup_Menu(mnb, mnb->popup_menu);
}

void add_Separator_To_Menu(menu_button *mnb) {
    if (!mnb || !mnb->popup_menu) return;
    
    GtkWidget *separator = gtk_separator_menu_item_new();
    gtk_menu_shell_append(GTK_MENU_SHELL(mnb->popup_menu), separator);
    gtk_widget_show(separator);
}


void set_MenuButton_Background_Color(menu_button *mnb, const gchar *color) {
    if (!mnb || !mnb->menu_button) return;
    
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    snprintf(css, sizeof(css), 
             "button { background-color: %s; }", color);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(mnb->menu_button);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void set_MenuButton_Color(menu_button *mnb, const gchar *color) {
    if (!mnb || !mnb->menu_button) return;
    
    // Get the label widget if it exists
    GtkWidget *child = gtk_bin_get_child(GTK_BIN(mnb->menu_button));
    if (child && GTK_IS_LABEL(child)) {
        GtkCssProvider *css_provider = gtk_css_provider_new();
        gchar css[256];
        
        snprintf(css, sizeof(css), "label { color: %s; }", color);
        
        GError *error = NULL;
        if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
            g_printerr("Error loading CSS: %s\n", error->message);
            g_error_free(error);
        } else {
            GtkStyleContext *context = gtk_widget_get_style_context(child);
            gtk_style_context_add_provider(context,
                                           GTK_STYLE_PROVIDER(css_provider),
                                           GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
        }
        
        g_object_unref(css_provider);
    }
}

void set_MenuButton_Font_Family(menu_button *mnb, const gchar *font_family) {
    if (!mnb || !mnb->menu_button) return;
    
    GtkWidget *child = gtk_bin_get_child(GTK_BIN(mnb->menu_button));
    if (child && GTK_IS_LABEL(child)) {
        gchar css[256];
        snprintf(css, sizeof(css), "label { font-family: '%s'; }", font_family);
        
        GtkCssProvider *css_provider = gtk_css_provider_new();
        GError *error = NULL;
        
        if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
            g_printerr("Error loading CSS: %s\n", error->message);
            g_error_free(error);
        } else {
            GtkStyleContext *context = gtk_widget_get_style_context(child);
            gtk_style_context_add_provider(context,
                                           GTK_STYLE_PROVIDER(css_provider),
                                           GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
        }
        
        g_object_unref(css_provider);
    }
}

void set_MenuButton_Label_Style(menu_button *mnb, const gchar *style) {
    if (!mnb || !mnb->menu_button) return;
    
    GtkWidget *child = gtk_bin_get_child(GTK_BIN(mnb->menu_button));
    if (!child || !GTK_IS_LABEL(child)) return;
    
    PangoAttrList *attrs = pango_attr_list_new();
    gchar **tokens = g_strsplit(style, " ", -1);
    gboolean has_style = FALSE;
    
    for (gint i = 0; tokens[i] != NULL; i++) {
        if (g_strcmp0(tokens[i], "bold") == 0) {
            pango_attr_list_insert(attrs, pango_attr_weight_new(PANGO_WEIGHT_BOLD));
            has_style = TRUE;
        } 
        else if (g_strcmp0(tokens[i], "italic") == 0) {
            pango_attr_list_insert(attrs, pango_attr_style_new(PANGO_STYLE_ITALIC));
            has_style = TRUE;
        }
        else if (g_strcmp0(tokens[i], "underline") == 0) {
            pango_attr_list_insert(attrs, pango_attr_underline_new(PANGO_UNDERLINE_SINGLE));
            has_style = TRUE;
        }
        else if (g_strcmp0(tokens[i], "none") == 0) {
            pango_attr_list_unref(attrs);
            gtk_label_set_attributes(GTK_LABEL(child), NULL);
            g_strfreev(tokens);
            return;
        }
    }
    
    g_strfreev(tokens);
    
    if (has_style) {
        gtk_label_set_attributes(GTK_LABEL(child), attrs);
    }
    
    pango_attr_list_unref(attrs);
}

void set_MenuButton_Border_Radius(menu_button *mnb, gint radius) {
    if (!mnb || !mnb->menu_button) return;
    
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    
    snprintf(css, sizeof(css), 
             "button { border-radius: %dpx; }", radius);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(mnb->menu_button);
        gtk_style_context_add_provider(context,
                                       GTK_STYLE_PROVIDER(css_provider),
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_object_unref(css_provider);
}

void clear_Menu(menu_button *mnb) {
    if (!mnb || !mnb->popup_menu) return;
    
    // Destroy all children
    GList *children = gtk_container_get_children(GTK_CONTAINER(mnb->popup_menu));
    for (GList *iter = children; iter != NULL; iter = iter->next) {
        gtk_widget_destroy(GTK_WIDGET(iter->data));
    }
    g_list_free(children);
}

/*----------- Gestion Submenu -----------*/

submenu* create_submenu() {
    submenu *sm = malloc(sizeof(submenu));
    if (!sm) {
        printf("\n Erreur d'allocation");
        exit(0);
    }
    
    sm->menu = gtk_menu_new();
    sm->parent_item = NULL;
    sm->radio_group = NULL;
    
    return sm;
}

void add_Submenu_To_Menu(menu_button *mnb, const gchar *label, submenu *submenu) {
    if (!mnb) return;
    
    // Create menu if it doesn't exist
    if (!mnb->popup_menu) {
        mnb->popup_menu = gtk_menu_new();
    }
    
    GtkWidget *menu_item = gtk_menu_item_new_with_label(label);
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(menu_item), submenu->menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(mnb->popup_menu), menu_item);
    gtk_widget_show(menu_item);
    
    set_MenuButton_Popup_Menu(mnb, mnb->popup_menu);
}

void add_Submenu_Item(submenu *sm, const gchar *label, 
                      void (*callback)(GtkWidget *widget, gpointer user_data), 
                      gpointer user_data) {
    if (!sm || !sm->menu) return;
    
    GtkWidget *menu_item = gtk_menu_item_new_with_label(label);
    g_signal_connect(menu_item, "activate", G_CALLBACK(callback), user_data);
    gtk_menu_shell_append(GTK_MENU_SHELL(sm->menu), menu_item);
    gtk_widget_show(menu_item);
}

void add_Submenu_Item_With_Icon(submenu *sm, const gchar *label, const gchar *icon_name,
                                void (*callback)(GtkWidget *widget, gpointer user_data), 
                                gpointer user_data) {
    if (!sm || !sm->menu) return;
    
    GtkWidget *menu_item = gtk_menu_item_new();
    GtkWidget *hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    GtkWidget *icon = gtk_image_new_from_icon_name(icon_name, GTK_ICON_SIZE_MENU);
    GtkWidget *label_widget = gtk_label_new(label);
    
    gtk_box_pack_start(GTK_BOX(hbox), icon, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), label_widget, FALSE, FALSE, 0);
    gtk_widget_show_all(hbox);
    gtk_container_add(GTK_CONTAINER(menu_item), hbox);
    
    g_signal_connect(menu_item, "activate", G_CALLBACK(callback), user_data);
    gtk_menu_shell_append(GTK_MENU_SHELL(sm->menu), menu_item);
    gtk_widget_show(menu_item);
}

void add_Submenu_Check_Item(submenu *sm, const gchar *label, gboolean active,
                            void (*callback)(GtkWidget *widget, gpointer user_data), 
                            gpointer user_data) {
    if (!sm || !sm->menu) return;
    
    GtkWidget *menu_item = gtk_check_menu_item_new_with_label(label);
    gtk_check_menu_item_set_active(GTK_CHECK_MENU_ITEM(menu_item), active);
    g_signal_connect(menu_item, "toggled", G_CALLBACK(callback), user_data);
    gtk_menu_shell_append(GTK_MENU_SHELL(sm->menu), menu_item);
    gtk_widget_show(menu_item);
}

void add_Submenu_Radio_Item(submenu *sm, const gchar *label, gboolean active,
                            void (*callback)(GtkWidget *widget, gpointer user_data), 
                            gpointer user_data) {
    if (!sm || !sm->menu) return;
    
    GtkWidget *menu_item = gtk_radio_menu_item_new_with_label(sm->radio_group, label);
    sm->radio_group = gtk_radio_menu_item_get_group(GTK_RADIO_MENU_ITEM(menu_item));
    gtk_check_menu_item_set_active(GTK_CHECK_MENU_ITEM(menu_item), active);
    g_signal_connect(menu_item, "toggled", G_CALLBACK(callback), user_data);
    gtk_menu_shell_append(GTK_MENU_SHELL(sm->menu), menu_item);
    gtk_widget_show(menu_item);
}

void add_Submenu_Separator(submenu *sm) {
    if (!sm || !sm->menu) return;
    
    GtkWidget *separator = gtk_separator_menu_item_new();
    gtk_menu_shell_append(GTK_MENU_SHELL(sm->menu), separator);
    gtk_widget_show(separator);
}

void add_Submenu_Submenu(submenu *sm, const gchar *label, submenu *sub_sm) {
    if (!sm || !sm->menu || !sub_sm || !sub_sm->menu) return;
    
    GtkWidget *menu_item = gtk_menu_item_new_with_label(label);
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(menu_item), sub_sm->menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(sm->menu), menu_item);
    gtk_widget_show(menu_item);
}

void clear_Submenu(submenu *sm) {
    if (!sm || !sm->menu) return;
    
    GList *children = gtk_container_get_children(GTK_CONTAINER(sm->menu));
    for (GList *iter = children; iter != NULL; iter = iter->next) {
        gtk_widget_destroy(GTK_WIDGET(iter->data));
    }
    g_list_free(children);
    sm->radio_group = NULL;
}

GtkWidget* get_Submenu_Widget(submenu *sm) {
    return sm ? sm->menu : NULL;
}

void set_Submenu_Item_Enabled(submenu *sm, int item_index, gboolean enabled) {
    if (!sm || !sm->menu) return;
    
    GList *children = gtk_container_get_children(GTK_CONTAINER(sm->menu));
    GList *item = g_list_nth(children, item_index);
    if (item && item->data) {
        gtk_widget_set_sensitive(GTK_WIDGET(item->data), enabled);
    }
    g_list_free(children);
}

void set_Submenu_Item_Label(submenu *sm, int item_index, const gchar *label) {
    if (!sm || !sm->menu) return;
    
    GList *children = gtk_container_get_children(GTK_CONTAINER(sm->menu));
    GList *item = g_list_nth(children, item_index);
    if (item && item->data && GTK_IS_MENU_ITEM(item->data)) {
        gtk_menu_item_set_label(GTK_MENU_ITEM(item->data), label);
    }
    g_list_free(children);
}

void show_Submenu(submenu *sm) {
    if (!sm || !sm->menu) return;
    gtk_widget_show_all(sm->menu);
}

void hide_Submenu(submenu *sm) {
    if (!sm || !sm->menu) return;
    gtk_widget_hide(sm->menu);
}

void free_submenu(submenu *sm) {
    if (sm) {
        if (sm->menu) {
            gtk_widget_destroy(sm->menu);
        }
        sm->radio_group = NULL;
        free(sm);
    }
}
/*---------------- End Menu-submenu---------------*/


/*---------------- Headbar Menu -----------------*/

/*----------- Gestion Header Bar Menu -----------*/

headerbar_menu* create_default_headerbar_menu() {
    headerbar_menu *hbm = malloc(sizeof(headerbar_menu));
    if (!hbm) {
        printf("\n Erreur d'allocation");
        exit(0);
    }
    
    // Create main menu button
    hbm->menu = create_default_menu_button();
    hbm->menu_button = hbm->menu->menu_button;
    
    // Create submenus
    hbm->file_menu = create_submenu();
    hbm->edit_menu = create_submenu();
    hbm->view_menu = create_submenu();
    hbm->help_menu = create_submenu();
    
    // Set default title
    hbm->title = g_strdup("Menu");
    hbm->icon_name = NULL;
    
    set_MenuButton_Label(hbm->menu, "Menu");
    
    // Add main menus to the menu button
    add_Submenu_To_Menu(hbm->menu, "File", hbm->file_menu);
    add_Submenu_To_Menu(hbm->menu, "Edit", hbm->edit_menu);
    add_Submenu_To_Menu(hbm->menu, "View", hbm->view_menu);
    add_Submenu_To_Menu(hbm->menu, "Help", hbm->help_menu);
    
    return hbm;
}

void set_HeaderBarMenu_Title(headerbar_menu *hbm, gchar *title) {
    if (!hbm) return;
    
    if (hbm->title) g_free(hbm->title);
    hbm->title = g_strdup(title);
    set_MenuButton_Label(hbm->menu, title);
}

void set_HeaderBarMenu_Icon(headerbar_menu *hbm, gchar *icon_name) {
    if (!hbm) return;
    
    if (hbm->icon_name) g_free(hbm->icon_name);
    hbm->icon_name = g_strdup(icon_name);
    set_MenuButton_Icon(hbm->menu, icon_name);
}

void set_HeaderBarMenu_Size(headerbar_menu *hbm, int width, int height) {
    if (!hbm) return;
    set_MenuButton_Size(hbm->menu, width, height);
}

void add_FileMenu_Item(headerbar_menu *hbm, const gchar *label, 
                       void (*callback)(GtkWidget *widget, gpointer user_data), 
                       gpointer user_data) {
    if (!hbm || !hbm->file_menu) return;
    add_Submenu_Item(hbm->file_menu, label, callback, user_data);
}

void add_FileMenu_Item_With_Icon(headerbar_menu *hbm, const gchar *label, const gchar *icon_name,
                                 void (*callback)(GtkWidget *widget, gpointer user_data), 
                                 gpointer user_data) {
    if (!hbm || !hbm->file_menu) return;
    add_Submenu_Item_With_Icon(hbm->file_menu, label, icon_name, callback, user_data);
}

void add_FileMenu_Check_Item(headerbar_menu *hbm, const gchar *label, gboolean active,
                             void (*callback)(GtkWidget *widget, gpointer user_data), 
                             gpointer user_data) {
    if (!hbm || !hbm->file_menu) return;
    add_Submenu_Check_Item(hbm->file_menu, label, active, callback, user_data);
}

void add_FileMenu_Radio_Item(headerbar_menu *hbm, const gchar *label, gboolean active,
                             void (*callback)(GtkWidget *widget, gpointer user_data), 
                             gpointer user_data) {
    if (!hbm || !hbm->file_menu) return;
    add_Submenu_Radio_Item(hbm->file_menu, label, active, callback, user_data);
}

void add_FileMenu_Separator(headerbar_menu *hbm) {
    if (!hbm || !hbm->file_menu) return;
    add_Submenu_Separator(hbm->file_menu);
}

void add_FileMenu_Submenu(headerbar_menu *hbm, const gchar *label, submenu *sub_sm) {
    if (!hbm || !hbm->file_menu) return;
    add_Submenu_Submenu(hbm->file_menu, label, sub_sm);
}

void add_EditMenu_Item(headerbar_menu *hbm, const gchar *label, 
                       void (*callback)(GtkWidget *widget, gpointer user_data), 
                       gpointer user_data) {
    if (!hbm || !hbm->edit_menu) return;
    add_Submenu_Item(hbm->edit_menu, label, callback, user_data);
}

void add_EditMenu_Item_With_Icon(headerbar_menu *hbm, const gchar *label, const gchar *icon_name,
                                 void (*callback)(GtkWidget *widget, gpointer user_data), 
                                 gpointer user_data) {
    if (!hbm || !hbm->edit_menu) return;
    add_Submenu_Item_With_Icon(hbm->edit_menu, label, icon_name, callback, user_data);
}

void add_EditMenu_Check_Item(headerbar_menu *hbm, const gchar *label, gboolean active,
                             void (*callback)(GtkWidget *widget, gpointer user_data), 
                             gpointer user_data) {
    if (!hbm || !hbm->edit_menu) return;
    add_Submenu_Check_Item(hbm->edit_menu, label, active, callback, user_data);
}

void add_EditMenu_Separator(headerbar_menu *hbm) {
    if (!hbm || !hbm->edit_menu) return;
    add_Submenu_Separator(hbm->edit_menu);
}

void add_ViewMenu_Item(headerbar_menu *hbm, const gchar *label, 
                       void (*callback)(GtkWidget *widget, gpointer user_data), 
                       gpointer user_data) {
    if (!hbm || !hbm->view_menu) return;
    add_Submenu_Item(hbm->view_menu, label, callback, user_data);
}

void add_ViewMenu_Check_Item(headerbar_menu *hbm, const gchar *label, gboolean active,
                             void (*callback)(GtkWidget *widget, gpointer user_data), 
                             gpointer user_data) {
    if (!hbm || !hbm->view_menu) return;
    add_Submenu_Check_Item(hbm->view_menu, label, active, callback, user_data);
}

void add_ViewMenu_Radio_Item(headerbar_menu *hbm, const gchar *label, gboolean active,
                             void (*callback)(GtkWidget *widget, gpointer user_data), 
                             gpointer user_data) {
    if (!hbm || !hbm->view_menu) return;
    add_Submenu_Radio_Item(hbm->view_menu, label, active, callback, user_data);
}

void add_ViewMenu_Separator(headerbar_menu *hbm) {
    if (!hbm || !hbm->view_menu) return;
    add_Submenu_Separator(hbm->view_menu);
}

void add_HelpMenu_Item(headerbar_menu *hbm, const gchar *label, 
                       void (*callback)(GtkWidget *widget, gpointer user_data), 
                       gpointer user_data) {
    if (!hbm || !hbm->help_menu) return;
    add_Submenu_Item(hbm->help_menu, label, callback, user_data);
}

void add_HelpMenu_Item_With_Icon(headerbar_menu *hbm, const gchar *label, const gchar *icon_name,
                                 void (*callback)(GtkWidget *widget, gpointer user_data), 
                                 gpointer user_data) {
    if (!hbm || !hbm->help_menu) return;
    add_Submenu_Item_With_Icon(hbm->help_menu, label, icon_name, callback, user_data);
}

void add_HelpMenu_Separator(headerbar_menu *hbm) {
    if (!hbm || !hbm->help_menu) return;
    add_Submenu_Separator(hbm->help_menu);
}

void add_Custom_Menu(headerbar_menu *hbm, const gchar *menu_name, submenu *custom_menu) {
    if (!hbm || !hbm->menu) return;
    add_Submenu_To_Menu(hbm->menu, menu_name, custom_menu);
}

void set_HeaderBarMenu_Background_Color(headerbar_menu *hbm, const gchar *color) {
    if (!hbm) return;
    set_MenuButton_Background_Color(hbm->menu, color);
}

void set_HeaderBarMenu_Color(headerbar_menu *hbm, const gchar *color) {
    if (!hbm) return;
    set_MenuButton_Color(hbm->menu, color);
}

void set_HeaderBarMenu_Font_Family(headerbar_menu *hbm, const gchar *font_family) {
    if (!hbm) return;
    set_MenuButton_Font_Family(hbm->menu, font_family);
}

void set_HeaderBarMenu_Label_Style(headerbar_menu *hbm, const gchar *style) {
    if (!hbm) return;
    set_MenuButton_Label_Style(hbm->menu, style);
}

void set_HeaderBarMenu_Border_Radius(headerbar_menu *hbm, gint radius) {
    if (!hbm) return;
    set_MenuButton_Border_Radius(hbm->menu, radius);
}

void set_HeaderBarMenu_Direction(headerbar_menu *hbm, GtkArrowType direction) {
    if (!hbm) return;
    set_MenuButton_Direction(hbm->menu, direction);
}

void Add_HeaderBarMenu_To_HeaderBar_Start(header_bar *hdb, headerbar_menu *hbm) {
    if (!hdb || !hbm) return;
    Add_MenuButton_To_HeaderBar_Start(hdb, hbm->menu);
}

void Add_HeaderBarMenu_To_HeaderBar_End(header_bar *hdb, headerbar_menu *hbm) {
    if (!hdb || !hbm) return;
    Add_MenuButton_To_HeaderBar_End(hdb, hbm->menu);
}

GtkWidget* get_HeaderBarMenu_Widget(headerbar_menu *hbm) {
    return hbm ? hbm->menu_button : NULL;
}

void free_headerbar_menu(headerbar_menu *hbm) {
    if (hbm) {
        if (hbm->file_menu) free_submenu(hbm->file_menu);
        if (hbm->edit_menu) free_submenu(hbm->edit_menu);
        if (hbm->view_menu) free_submenu(hbm->view_menu);
        if (hbm->help_menu) free_submenu(hbm->help_menu);
        if (hbm->menu) free(hbm->menu);
        if (hbm->title) g_free(hbm->title);
        if (hbm->icon_name) g_free(hbm->icon_name);
        free(hbm);
    }
}
/*---------------- End Headerbar Menu ----------------*/




/*---------------- Traditional Headerbar Menu ----------------*/
/*----------- Gestion Menu Bar (Traditional) - Simplified ----------*/

/*----------- Core Functions ----------*/

tradmenu* tradmenu_new(void) {
    tradmenu *tm = malloc(sizeof(tradmenu));
    if (!tm) exit(0);
    
    tm->menu_bar = gtk_menu_bar_new();
    
    // Create File menu
    GtkWidget *file_item = gtk_menu_item_new_with_label("File");
    tm->file_menu = gtk_menu_new();
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(file_item), tm->file_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(tm->menu_bar), file_item);
    
    // Create Edit menu
    GtkWidget *edit_item = gtk_menu_item_new_with_label("Edit");
    tm->edit_menu = gtk_menu_new();
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(edit_item), tm->edit_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(tm->menu_bar), edit_item);
    
    // Create View menu
    GtkWidget *view_item = gtk_menu_item_new_with_label("View");
    tm->view_menu = gtk_menu_new();
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(view_item), tm->view_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(tm->menu_bar), view_item);
    
    // Create Help menu
    GtkWidget *help_item = gtk_menu_item_new_with_label("Help");
    tm->help_menu = gtk_menu_new();
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(help_item), tm->help_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(tm->menu_bar), help_item);
    
    tm->radio_group_file = NULL;
    tm->radio_group_edit = NULL;
    tm->radio_group_view = NULL;
    tm->submenu_radio_group = NULL;
    
    gtk_widget_show_all(tm->menu_bar);
    return tm;
}

static GtkWidget* get_menu_by_name(tradmenu *tm, const char *menu) {
    if (strcmp(menu, "File") == 0) return tm->file_menu;
    if (strcmp(menu, "Edit") == 0) return tm->edit_menu;
    if (strcmp(menu, "View") == 0) return tm->view_menu;
    if (strcmp(menu, "Help") == 0) return tm->help_menu;
    return NULL;
}

void tradmenu_add_item(tradmenu *tm, const char *menu, const char *label, void (*cb)()) {
    GtkWidget *m = get_menu_by_name(tm, menu);
    if (!m) return;
    
    GtkWidget *item = gtk_menu_item_new_with_label(label);
    g_signal_connect(item, "activate", G_CALLBACK(cb), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(m), item);
    gtk_widget_show(item);
}

void tradmenu_add_item_icon(tradmenu *tm, const char *menu, const char *label, const char *icon, void (*cb)()) {
    GtkWidget *m = get_menu_by_name(tm, menu);
    if (!m) return;
    
    GtkWidget *item = gtk_menu_item_new();
    GtkWidget *hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    GtkWidget *img = gtk_image_new_from_icon_name(icon, GTK_ICON_SIZE_MENU);
    GtkWidget *lbl = gtk_label_new(label);
    
    gtk_box_pack_start(GTK_BOX(hbox), img, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), lbl, FALSE, FALSE, 0);
    gtk_widget_show_all(hbox);
    gtk_container_add(GTK_CONTAINER(item), hbox);
    g_signal_connect(item, "activate", G_CALLBACK(cb), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(m), item);
    gtk_widget_show(item);
}

void tradmenu_add_check(tradmenu *tm, const char *menu, const char *label, int active, void (*cb)()) {
    GtkWidget *m = get_menu_by_name(tm, menu);
    if (!m) return;
    
    GtkWidget *item = gtk_check_menu_item_new_with_label(label);
    gtk_check_menu_item_set_active(GTK_CHECK_MENU_ITEM(item), active);
    g_signal_connect(item, "toggled", G_CALLBACK(cb), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(m), item);
    gtk_widget_show(item);
}

void tradmenu_add_radio(tradmenu *tm, const char *menu, const char *label, int active, void (*cb)()) {
    GtkWidget *m = get_menu_by_name(tm, menu);
    if (!m) return;
    
    GSList **group = NULL;
    if (strcmp(menu, "File") == 0) group = &tm->radio_group_file;
    if (strcmp(menu, "Edit") == 0) group = &tm->radio_group_edit;
    if (strcmp(menu, "View") == 0) group = &tm->radio_group_view;
    
    GtkWidget *item = gtk_radio_menu_item_new_with_label(*group, label);
    *group = gtk_radio_menu_item_get_group(GTK_RADIO_MENU_ITEM(item));
    gtk_check_menu_item_set_active(GTK_CHECK_MENU_ITEM(item), active);
    g_signal_connect(item, "toggled", G_CALLBACK(cb), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(m), item);
    gtk_widget_show(item);
}

void tradmenu_add_sep(tradmenu *tm, const char *menu) {
    GtkWidget *m = get_menu_by_name(tm, menu);
    if (!m) return;
    
    GtkWidget *sep = gtk_separator_menu_item_new();
    gtk_menu_shell_append(GTK_MENU_SHELL(m), sep);
    gtk_widget_show(sep);
}

void tradmenu_add_sub(tradmenu *tm, const char *menu, const char *label, tradmenu *sub) {
    GtkWidget *m = get_menu_by_name(tm, menu);
    if (!m || !sub) return;
    
    GtkWidget *item = gtk_menu_item_new_with_label(label);
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(item), sub->menu_bar);
    gtk_menu_shell_append(GTK_MENU_SHELL(m), item);
    gtk_widget_show(item);
}

void tradmenu_set_style(tradmenu *tm, const char *bg, const char *text, const char *font) {
    if (!tm) return;
    
    GtkCssProvider *css = gtk_css_provider_new();
    GString *css_str = g_string_new("");
    
    if (bg) g_string_append_printf(css_str, "menubar { background-color: %s; }", bg);
    if (text) g_string_append_printf(css_str, "menubar menuitem { color: %s; }", text);
    if (font) g_string_append_printf(css_str, "menubar menuitem { font-family: '%s'; }", font);
    
    GError *err = NULL;
    gtk_css_provider_load_from_data(css, css_str->str, -1, &err);
    if (!err) {
        GtkStyleContext *ctx = gtk_widget_get_style_context(tm->menu_bar);
        gtk_style_context_add_provider(ctx, GTK_STYLE_PROVIDER(css), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    
    g_string_free(css_str, TRUE);
    g_object_unref(css);
}

void tradmenu_attach(tradmenu *tm, window *window) {
    if (!tm || !window->win) return;
    
    GList *children = gtk_container_get_children(GTK_CONTAINER(window->win));
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    
    gtk_box_pack_start(GTK_BOX(vbox), tm->menu_bar, FALSE, FALSE, 0);
    
    for (GList *iter = children; iter; iter = iter->next) {
        GtkWidget *child = GTK_WIDGET(iter->data);
        gtk_container_remove(GTK_CONTAINER(window->win), child);
        gtk_box_pack_start(GTK_BOX(vbox), child, TRUE, TRUE, 0);
    }
    g_list_free(children);
    
    gtk_container_add(GTK_CONTAINER(window->win), vbox);
    gtk_widget_show_all(vbox);
}

/*----------- Submenu Functions ----------*/

tradmenu* tradmenu_submenu_new(void) {
    tradmenu *sub = malloc(sizeof(tradmenu));
    if (!sub) exit(0);
    
    sub->menu_bar = gtk_menu_new();
    sub->file_menu = NULL;
    sub->edit_menu = NULL;
    sub->view_menu = NULL;
    sub->help_menu = NULL;
    sub->radio_group_file = NULL;
    sub->radio_group_edit = NULL;
    sub->radio_group_view = NULL;
    sub->submenu_radio_group = NULL;
    
    return sub;
}

void tradmenu_sub_add_item(tradmenu *sub, const char *label, void (*cb)()) {
    if (!sub || !sub->menu_bar) return;
    
    GtkWidget *item = gtk_menu_item_new_with_label(label);
    g_signal_connect(item, "activate", G_CALLBACK(cb), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(sub->menu_bar), item);
    gtk_widget_show(item);
}

void tradmenu_sub_add_item_icon(tradmenu *sub, const char *label, const char *icon, void (*cb)()) {
    if (!sub || !sub->menu_bar) return;
    
    GtkWidget *item = gtk_menu_item_new();
    GtkWidget *hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    GtkWidget *img = gtk_image_new_from_icon_name(icon, GTK_ICON_SIZE_MENU);
    GtkWidget *lbl = gtk_label_new(label);
    
    gtk_box_pack_start(GTK_BOX(hbox), img, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox), lbl, FALSE, FALSE, 0);
    gtk_widget_show_all(hbox);
    gtk_container_add(GTK_CONTAINER(item), hbox);
    g_signal_connect(item, "activate", G_CALLBACK(cb), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(sub->menu_bar), item);
    gtk_widget_show(item);
}

void tradmenu_sub_add_check(tradmenu *sub, const char *label, int active, void (*cb)()) {
    if (!sub || !sub->menu_bar) return;
    
    GtkWidget *item = gtk_check_menu_item_new_with_label(label);
    gtk_check_menu_item_set_active(GTK_CHECK_MENU_ITEM(item), active);
    g_signal_connect(item, "toggled", G_CALLBACK(cb), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(sub->menu_bar), item);
    gtk_widget_show(item);
}

void tradmenu_sub_add_radio(tradmenu *sub, const char *label, int active, void (*cb)()) {
    if (!sub || !sub->menu_bar) return;
    
    GtkWidget *item = gtk_radio_menu_item_new_with_label(sub->submenu_radio_group, label);
    sub->submenu_radio_group = gtk_radio_menu_item_get_group(GTK_RADIO_MENU_ITEM(item));
    gtk_check_menu_item_set_active(GTK_CHECK_MENU_ITEM(item), active);
    g_signal_connect(item, "toggled", G_CALLBACK(cb), NULL);
    gtk_menu_shell_append(GTK_MENU_SHELL(sub->menu_bar), item);
    gtk_widget_show(item);
}

void tradmenu_sub_add_sep(tradmenu *sub) {
    if (!sub || !sub->menu_bar) return;
    
    GtkWidget *sep = gtk_separator_menu_item_new();
    gtk_menu_shell_append(GTK_MENU_SHELL(sub->menu_bar), sep);
    gtk_widget_show(sep);
}

void Add_Tradmenu_To_Window(window *wn_info, tradmenu *tm){
    if (!wn_info || !tm) return;
    gtk_container_add(GTK_CONTAINER(wn_info->win), tm->menu_bar);
}

/*----------- Helper Functions ----------*/

GtkWidget* tradmenu_get_widget(tradmenu *tm) {
    return tm ? tm->menu_bar : NULL;
}

void tradmenu_free(tradmenu *tm) {
    if (tm) {
        tm->radio_group_file = NULL;
        tm->radio_group_edit = NULL;
        tm->radio_group_view = NULL;
        tm->submenu_radio_group = NULL;
        if (tm->menu_bar) gtk_widget_destroy(tm->menu_bar);
        free(tm);
    }
}





/*---------------- Add To Containers Types ----------------*/
void Add_Button_To_Window(window *wn_info, button *btn){
    gtk_container_add(GTK_CONTAINER(wn_info->win),btn->button);
}

void Add_Button_To_HeaderBar_End(header_bar *hdb, button *btn){
    gtk_header_bar_pack_end(GTK_HEADER_BAR(hdb->header_bar),btn->button);
}

void Add_Button_To_HeaderBar_Start(header_bar *hdb, button *btn){
    gtk_header_bar_pack_start(GTK_HEADER_BAR(hdb->header_bar),btn->button);
}

void Add_HeaderBar_To_Window(window *wn_info, header_bar *hdb){
    gtk_container_add(GTK_CONTAINER(wn_info->win),hdb->header_bar);
}

void Add_Label_To_HeaderBar_Start(header_bar *hdb, label *lb){
    gtk_header_bar_pack_start(GTK_HEADER_BAR(hdb->header_bar),lb->label);
}

void Add_Label_To_HeaderBar_End(header_bar *hdb, label *lb){
    gtk_header_bar_pack_end(GTK_HEADER_BAR(hdb->header_bar),lb->label);
}

void Add_Label_To_Window(window *wn_info, label *lb){
    gtk_container_add(GTK_CONTAINER(wn_info->win),lb->label);
}

void Add_ProgressBar_To_Window(window *wn_info, progress_bar *pb){
    gtk_container_add(GTK_CONTAINER(wn_info->win),pb->progress);
}

void Add_ProgressBar_To_HeaderBar_Start(header_bar *hdb, progress_bar *pb){
    gtk_header_bar_pack_start(GTK_HEADER_BAR(hdb->header_bar),pb->progress);
}

void Add_ProgressBar_To_HeaderBar_End(header_bar *hdb, progress_bar *pb){
    gtk_header_bar_pack_end(GTK_HEADER_BAR(hdb->header_bar),pb->progress);
}
void Add_Spinner_To_Window(window *wn_info, spinner *spin) {
    if (!wn_info || !spin) return;
    gtk_container_add(GTK_CONTAINER(wn_info->win), get_spinner_widget(spin));
}

void Add_Spinner_To_HeaderBar_Start(header_bar *hdb, spinner *spin) {
    if (!hdb || !spin) return;
    gtk_header_bar_pack_start(GTK_HEADER_BAR(hdb->header_bar), get_spinner_widget(spin));
}

void Add_Spinner_To_HeaderBar_End(header_bar *hdb, spinner *spin) {
    if (!hdb || !spin) return;
    gtk_header_bar_pack_end(GTK_HEADER_BAR(hdb->header_bar), get_spinner_widget(spin));
}

void Add_Image_To_Window(window *wn_info, image *im) {
    if (!wn_info || !im) return;
    gtk_container_add(GTK_CONTAINER(wn_info->win), im->image);
}

void Add_Image_To_HeaderBar_Start(header_bar *hdb, image *im) {
    if (!hdb || !im) return;
    gtk_header_bar_pack_start(GTK_HEADER_BAR(hdb->header_bar), im->image);
}

void Add_Image_To_HeaderBar_End(header_bar *hdb, image *im) {
    if (!hdb || !im) return;
    gtk_header_bar_pack_end(GTK_HEADER_BAR(hdb->header_bar), im->image);
}

void Add_RadioButton_To_Window(window *wn_info, radio_button *rdb) {
    if (!wn_info || !rdb) return;
    gtk_container_add(GTK_CONTAINER(wn_info->win), rdb->radio_button);
}

void Add_RadioButton_To_HeaderBar_Start(header_bar *hdb, radio_button *rdb) {
    if (!hdb || !rdb) return;
    gtk_header_bar_pack_start(GTK_HEADER_BAR(hdb->header_bar), rdb->radio_button);
}

void Add_RadioButton_To_HeaderBar_End(header_bar *hdb, radio_button *rdb) {
    if (!hdb || !rdb) return;
    gtk_header_bar_pack_end(GTK_HEADER_BAR(hdb->header_bar), rdb->radio_button);
}

void Add_CheckButton_To_Window(window *wn_info, check_button *chb) {
    if (!wn_info || !chb) return;
    gtk_container_add(GTK_CONTAINER(wn_info->win), chb->checkbutton);
}

void Add_CheckButton_To_HeaderBar_Start(header_bar *hdb, check_button *chb) {
    if (!hdb || !chb) return;
    gtk_header_bar_pack_start(GTK_HEADER_BAR(hdb->header_bar), chb->checkbutton);
}

void Add_CheckButton_To_HeaderBar_End(header_bar *hdb, check_button *chb) {
    if (!hdb || !chb) return;
    gtk_header_bar_pack_end(GTK_HEADER_BAR(hdb->header_bar), chb->checkbutton);
}

void Add_ToggleButton_To_Window(window *wn_info, toggle_button *tgb) {
    if (!wn_info || !tgb) return;
    gtk_container_add(GTK_CONTAINER(wn_info->win), tgb->toggle_button);
}

void Add_ToggleButton_To_HeaderBar_Start(header_bar *hdb, toggle_button *tgb) {
    if (!hdb || !tgb) return;
    gtk_header_bar_pack_start(GTK_HEADER_BAR(hdb->header_bar), tgb->toggle_button);
}

void Add_ToggleButton_To_HeaderBar_End(header_bar *hdb, toggle_button *tgb) {
    if (!hdb || !tgb) return;
    gtk_header_bar_pack_end(GTK_HEADER_BAR(hdb->header_bar), tgb->toggle_button);
}

void Add_LinkButton_To_Window(window *wn_info, link_button *lnb) {
    if (!wn_info || !lnb) return;
    gtk_container_add(GTK_CONTAINER(wn_info->win), lnb->link_button);
}

void Add_LinkButton_To_HeaderBar_Start(header_bar *hdb, link_button *lnb) {
    if (!hdb || !lnb) return;
    gtk_header_bar_pack_start(GTK_HEADER_BAR(hdb->header_bar), lnb->link_button);
}

void Add_LinkButton_To_HeaderBar_End(header_bar *hdb, link_button *lnb) {
    if (!hdb || !lnb) return;
    gtk_header_bar_pack_end(GTK_HEADER_BAR(hdb->header_bar), lnb->link_button);
}

void Add_MenuButton_To_Window(window *wn_info, menu_button *mnb) {
    if (!wn_info || !mnb) return;
    gtk_container_add(GTK_CONTAINER(wn_info->win), mnb->menu_button);
}

void Add_MenuButton_To_HeaderBar_Start(header_bar *hdb, menu_button *mnb) {
    if (!hdb || !mnb) return;
    gtk_header_bar_pack_start(GTK_HEADER_BAR(hdb->header_bar), mnb->menu_button);
}

void Add_MenuButton_To_HeaderBar_End(header_bar *hdb, menu_button *mnb) {
    if (!hdb || !mnb) return;
    gtk_header_bar_pack_end(GTK_HEADER_BAR(hdb->header_bar), mnb->menu_button);
}

void Add_Tradmenu_To_HeaderBar(header_bar *hdb, tradmenu *tm) {
    if (!hdb || !tm) return;
    
    // Create a box to hold the menu bar
    GtkWidget *menu_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_box_pack_start(GTK_BOX(menu_box), tm->menu_bar, FALSE, FALSE, 0);
    
    // Add the menu box to the header bar start position
    gtk_header_bar_pack_start(GTK_HEADER_BAR(hdb->header_bar), menu_box);
    gtk_widget_show_all(menu_box);
}
/*----- End of header_bar -----*/

/*----- Box Structure ----*/
/*----------- Gestion Box -----------*/

box* create_box(GtkOrientation orientation, int spacing, gboolean homogeneous) {
    box *bx = malloc(sizeof(box));
    if (!bx) {
        printf("\n Erreur d'allocation");
        exit(0);
    }
    
    bx->orientation = orientation;
    bx->spacing = spacing;
    bx->homogeneous = homogeneous;
    bx->expand = FALSE;
    bx->fill = TRUE;
    bx->padding = 0;
    
    bx->box = gtk_box_new(orientation, spacing);
    gtk_box_set_homogeneous(GTK_BOX(bx->box), homogeneous);
    
    return bx;
}

box* create_hbox(int spacing, gboolean homogeneous) {
    return create_box(GTK_ORIENTATION_HORIZONTAL, spacing, homogeneous);
}

box* create_vbox(int spacing, gboolean homogeneous) {
    return create_box(GTK_ORIENTATION_VERTICAL, spacing, homogeneous);
}

void set_Box_Size(box *bx, int width, int height) {
    if (!bx || !bx->box) return;
    gtk_widget_set_size_request(bx->box, width, height);
}

void set_Box_Spacing(box *bx, int spacing) {
    if (!bx || !bx->box) return;
    bx->spacing = spacing;
    gtk_box_set_spacing(GTK_BOX(bx->box), spacing);
}

void set_Box_Homogeneous(box *bx, gboolean homogeneous) {
    if (!bx || !bx->box) return;
    bx->homogeneous = homogeneous;
    gtk_box_set_homogeneous(GTK_BOX(bx->box), homogeneous);
}

void set_Box_Orientation(box *bx, GtkOrientation orientation) {
    if (!bx || !bx->box) return;
    bx->orientation = orientation;
    gtk_orientable_set_orientation(GTK_ORIENTABLE(bx->box), orientation);
}

void set_Box_Border_Width(box *bx, int border_width) {
    if (!bx || !bx->box) return;
    gtk_container_set_border_width(GTK_CONTAINER(bx->box), border_width);
}

void set_Box_Background_Color(box *bx, const gchar *color) {
    if (!bx || !bx->box) return;
    
    GtkCssProvider *css_provider = gtk_css_provider_new();
    gchar css[256];
    snprintf(css, sizeof(css), "box { background-color: %s; }", color);
    
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(bx->box);
        gtk_style_context_add_provider(context, GTK_STYLE_PROVIDER(css_provider), 
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    g_object_unref(css_provider);
}

void set_Box_Margin(box *bx, int top, int bottom, int left, int right) {
    if (!bx || !bx->box) return;
    
    gchar css[256];
    snprintf(css, sizeof(css), 
             "box { margin-top: %dpx; margin-bottom: %dpx; margin-left: %dpx; margin-right: %dpx; }",
             top, bottom, left, right);
    
    GtkCssProvider *css_provider = gtk_css_provider_new();
    GError *error = NULL;
    if (!gtk_css_provider_load_from_data(css_provider, css, -1, &error)) {
        g_printerr("Error loading CSS: %s\n", error->message);
        g_error_free(error);
    } else {
        GtkStyleContext *context = gtk_widget_get_style_context(bx->box);
        gtk_style_context_add_provider(context, GTK_STYLE_PROVIDER(css_provider), 
                                       GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    }
    g_object_unref(css_provider);
}

void set_Box_Margin_All(box *bx, int margin) {
    set_Box_Margin(bx, margin, margin, margin, margin);
}

void set_Box_Expand(box *bx, gboolean expand) {
    if (!bx) return;
    bx->expand = expand;
}

void set_Box_Fill(box *bx, gboolean fill) {
    if (!bx) return;
    bx->fill = fill;
}

void set_Box_Padding(box *bx, guint padding) {
    if (!bx) return;
    bx->padding = padding;
}

void set_Box_Visible(box *bx, gboolean visible) {
    if (!bx || !bx->box) return;
    if (visible)
        gtk_widget_show(bx->box);
    else
        gtk_widget_hide(bx->box);
}

void set_Box_Sensitive(box *bx, gboolean sensitive) {
    if (!bx || !bx->box) return;
    gtk_widget_set_sensitive(bx->box, sensitive);
}

void add_To_Box(box *bx, GtkWidget *widget) {
    if (!bx || !bx->box || !widget) return;
    gtk_box_pack_start(GTK_BOX(bx->box), widget, bx->expand, bx->fill, bx->padding);
    gtk_widget_show(widget);
}

void add_To_Box_With_Properties(box *bx, GtkWidget *widget, gboolean expand, gboolean fill, guint padding) {
    if (!bx || !bx->box || !widget) return;
    gtk_box_pack_start(GTK_BOX(bx->box), widget, expand, fill, padding);
    gtk_widget_show(widget);
}

void add_Button_To_Box(box *bx, button *btn) {
    if (!bx || !btn) return;
    add_To_Box(bx, btn->button);
}

void add_Label_To_Box(box *bx, label *lb) {
    if (!bx || !lb) return;
    add_To_Box(bx, lb->label);
}

void add_ProgressBar_To_Box(box *bx, progress_bar *pb) {
    if (!bx || !pb) return;
    add_To_Box(bx, pb->progress);
}

void add_Spinner_To_Box(box *bx, spinner *spin) {
    if (!bx || !spin) return;
    add_To_Box(bx, get_spinner_widget(spin));
}

void add_Image_To_Box(box *bx, image *im) {
    if (!bx || !im) return;
    add_To_Box(bx, im->image);
}

void add_RadioButton_To_Box(box *bx, radio_button *rdb) {
    if (!bx || !rdb) return;
    add_To_Box(bx, rdb->radio_button);
}

void add_CheckButton_To_Box(box *bx, check_button *chb) {
    if (!bx || !chb) return;
    add_To_Box(bx, chb->checkbutton);
}

void add_ToggleButton_To_Box(box *bx, toggle_button *tgb) {
    if (!bx || !tgb) return;
    add_To_Box(bx, tgb->toggle_button);
}

void add_LinkButton_To_Box(box *bx, link_button *lnb) {
    if (!bx || !lnb) return;
    add_To_Box(bx, lnb->link_button);
}

void add_MenuButton_To_Box(box *bx, menu_button *mnb) {
    if (!bx || !mnb) return;
    add_To_Box(bx, mnb->menu_button);
}

void add_Box_To_Box(box *parent, box *child) {
    if (!parent || !child) return;
    add_To_Box(parent, child->box);
}

void add_Tradmenu_To_Box(box *bx, tradmenu *tm) {
    if (!bx || !tm) return;
    add_To_Box(bx, tm->menu_bar);
}

void remove_From_Box(box *bx, GtkWidget *widget) {
    if (!bx || !bx->box || !widget) return;
    gtk_container_remove(GTK_CONTAINER(bx->box), widget);
}

void clear_Box(box *bx) {
    if (!bx || !bx->box) return;
    
    GList *children = gtk_container_get_children(GTK_CONTAINER(bx->box));
    for (GList *iter = children; iter != NULL; iter = iter->next) {
        gtk_widget_destroy(GTK_WIDGET(iter->data));
    }
    g_list_free(children);
}

GtkWidget* get_Box_Widget(box *bx) {
    return bx ? bx->box : NULL;
}

int get_Box_Spacing(box *bx) {
    return bx ? bx->spacing : 0;
}

gboolean get_Box_Homogeneous(box *bx) {
    return bx ? bx->homogeneous : FALSE;
}

GtkOrientation get_Box_Orientation(box *bx) {
    return bx ? bx->orientation : GTK_ORIENTATION_HORIZONTAL;
}

void add_Box_To_Window(window *wn, box *bx) {
    if (!wn || !bx) return;
    gtk_container_add(GTK_CONTAINER(wn->win), bx->box);
}

void add_Box_To_HeaderBar_Start(header_bar *hdb, box *bx) {
    if (!hdb || !bx) return;
    gtk_header_bar_pack_start(GTK_HEADER_BAR(hdb->header_bar), bx->box);
}

void add_Box_To_HeaderBar_End(header_bar *hdb, box *bx) {
    if (!hdb || !bx) return;
    gtk_header_bar_pack_end(GTK_HEADER_BAR(hdb->header_bar), bx->box);
}

void free_box(box *bx) {
    if (bx) {
        if (bx->box) {
            gtk_widget_destroy(bx->box);
        }
        free(bx);
    }
}









/*----------- Helper Functions for Menu Items -----------*/

const gchar* get_MenuItem_Label(GtkWidget *widget) {
    if (!widget || !GTK_IS_MENU_ITEM(widget)) return NULL;
    return gtk_menu_item_get_label(GTK_MENU_ITEM(widget));
}

gboolean get_CheckMenuItem_Active(GtkWidget *widget) {
    if (!widget || !GTK_IS_CHECK_MENU_ITEM(widget)) return FALSE;
    return gtk_check_menu_item_get_active(GTK_CHECK_MENU_ITEM(widget));
}

gboolean get_RadioMenuItem_Active(GtkWidget *widget) {
    if (!widget || !GTK_IS_RADIO_MENU_ITEM(widget)) return FALSE;
    return gtk_check_menu_item_get_active(GTK_CHECK_MENU_ITEM(widget));
}