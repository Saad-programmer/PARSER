#include<gtk/gtk.h>
#include<string.h>
#include<stdio.h>

void ProgramStart();

void ProgramEnd();

void MainStart();

// Variables globales pour la gestion des images servant a la gestion des widgets
//GtkWidget *im = NULL;// it is a global variable for the image widget that will be created in the make_image function
//GtkWidget *im1 = NULL;// it is a global variable for the image widget that will be created in the make_image function

/*
--------- Gestion infos de chaque widget ---------
*/ 
typedef struct cr{
    gchar *info;
    int Idelem;
}info; // cette structure est utile pour la gestion des infos de chaque widget
//info *creer_initialiser_info(); // cette fonction sert a creer et initialiser une structure info
//void remplir_info(info *in,gchar *info_1);// cette fonction sert a remplir une structure info
//void epurer_blan(FILE *f1); // cette fonction sert a epurer les espaces en debut de ligne


/*
--------- Gestion des fenetres ---------
*/
typedef struct win {
    GtkWidget *win;
    info *back; // Background image path
    GtkWindowType type_win;
    gchar *title;
    gboolean resizable;
    gboolean modal;
    int default_size[2];
    int request_size[2];
    gchar *icon;
    double opacity;
    gboolean fullscreen;
    gboolean keep_below;
    GtkWidget *drawing_area; // For background image
    GtkCssProvider *css_provider; // For background color
} window;// cette structure est utile pour la gestion des fenetres

window* create_default_window();
// cette fonction sert a creer et initialiser une structure window par defaut


static gboolean on_draw_event(GtkWidget *widget, cairo_t *cr, gpointer data);// cette fonction sert a afficher une image dans un widget



void set_Window_Title(window *wn_info,gchar *title);

void set_Window_Width(window *wn_info,int width);// cette fonction sert a definir la taille d'une fenetre

void set_Window_Height(window *wn_info,int height);// cette fonction sert a definir la taille d'une fenetre

void set_Window_Background_Image(window *wn_info, const gchar *image_path);// cette fonction sert a appliquer une image de fond a une fenetre

void set_Window_Background_Color(window *wn_info, const gchar *color);// cette fonction sert a appliquer une couleur de fond a une fenetre

void set_Window_Icon(window *wn_info, const gchar *icon_path);// cette fonction sert a appliquer une icone a une fenetre

void set_Window_Type(window *wn_info, GtkWindowType type);// cette fonction sert a definir le type d'une fenetre

void set_Window_Transparency(window *wn_info, double opacity);// cette fonction sert a definir la transparence d'une fenetre

void set_Window_Fullscreen(window *wn_info, gboolean fullscreen);// cette fonction sert a definir si une fenetre est en plein ecran

void set_Window_Modal(window *wn_info, gboolean modal);// cette fonction sert a definir si une fenetre est modale

void set_Window_Resizable(window *wn_info, gboolean resizable);// cette fonction sert a definir si une fenetre est redimensionnable

void Closing_Window(window *wn_info);// cette fonction sert a fermer une fenetre

void DisplayWindow(window *wn_info);// cette fonction sert a afficher une fenetre
/* ----------- End of window functions -----------*/



/* ---------- Gestion des header bars ----------*/

typedef struct hdb{
    GtkWidget *header_bar;
    gchar *title;                //gtk_header_bar_set_title ()
    gchar *sub_title;            //gtk_header_bar_set_subtitle ()
    gboolean close_button_show; //gtk_header_bar_set_show_close_button ()
    // menu:minimize,maximize,close
    gchar *decoration_layout;    //gtk_header_bar_set_decoration_layout ()

    // gtk_header_bar_pack_start ()
    // gtk_header_bar_pack_end ()
}header_bar;

header_bar* create_default_HeaderBar();

void set_HeaderBar_Title(header_bar *hdb,gchar *title);

void set_HeaderBar_Title_Style(header_bar *hdb, const gchar *style);

void set_HeaderBar_Icon(header_bar *hdb,gchar *icon_path);

void set_HeaderBar_Size(header_bar *hdb,int width,int height);

void Display_HeaderBar(header_bar *hdb);


/* ---------- End of header bars functions ----------*/



/*---------- Gestion Buttons ----------*/

typedef struct btn
{
    GtkWidget *button;
    gchar *back;//background
    gchar *signal;//signal
    gchar *label;                    //gtk_button_new_with_label ()
    gchar *mnemonic;                 //gtk_button_new_with_mnemonic ()
    gchar *button_from_icon_name;    //gtk_button_new_from_icon_name()
    //gchar icon_siz;
    GtkReliefStyle relief_type;     //gtk_button_set_relief();
    gboolean use_underline;         //gtk_button_set_use_underline ()
    GtkPositionType image_position; //gtk_button_set_image_position ()
    //gtk_button_set_image()
    //gtk_button_set_label()
}button;

button* create_default_button();

void set_Button_Label(button *btn,gchar *label);

void set_Button_Label_Style(button *btn, const gchar *style);

void set_Button_Background_Image(button *btn, const gchar *image_path);

void set_Button_Size(button *btn, int width, int height);

void set_Button_Background_Color(button *btn, const gchar *color);

void Display_Button(button *btn);

void set_Button_Signal(button *btn, const gchar *signal, void (*callback)(GtkWidget *widget, gpointer user_data));

void set_Button_Signal_Data(button *btn, const gchar *signal, void (*callback)(GtkWidget *widget, gpointer user_data), gpointer user_data);

/*---------- End of Buttons ----------*/


/*---------- Gestion Labels ----------*/
typedef struct lb{
    GtkWidget *label;
    gchar *label_name;//gtk_label_new ()
    gchar *label_with_mnemonic;//gtk_label_new_with_mnemonic()
    gchar *markup_text;//gtk_label_set_markup ()
    gchar *markup_text_with_mnemonic;//gtk_label_set_markup_with_mnemonic ()
    gchar *pattern;//gtk_label_set_pattern ()
    GtkJustification justify;//gtk_label_set_justify ()
    gdouble xalign;//gtk_label_set_xalign ()
    gdouble yalign;//gtk_label_set_yalign ()
    PangoEllipsizeMode ellipsis;//gtk_label_set_ellipsize ()
    gboolean selectable;//gtk_label_set_selectable()
}label;

label* create_default_label();

void set_Label_Text(label *lb,gchar *text);

void set_Label_Size(label *lb,int width,int height);

void set_Label_Color(label *lb, const gchar *color);

void set_Label_Style(label *lb, const gchar *font);

void set_Label_Font_Family(label *lb, const gchar *style);

void set_Label_Position(label *lb, const gchar *position);

void set_Label_Background_Color(label *lb, const gchar *color);

/*---------- End of Labels ----------*/


/*---------- Gestion Progress Bars ----------*/
typedef struct prog{
    GtkWidget *progress;
    gdouble fraction;           // gtk_progress_bar_set_fraction()
    gchar *text;                 // gtk_progress_bar_set_text()
    gchar *pulse_text;           // gtk_progress_bar_set_pulse_text()
    gboolean pulse;             // gtk_progress_bar_pulse()
    gboolean inverted;          // gtk_progress_bar_set_inverted()
    GtkOrientation orientation; // gtk_orientable_set_orientation()
    gdouble pulse_step;         // gtk_progress_bar_set_pulse_step()
    gboolean ellipsize;         // gtk_progress_bar_set_ellipsize()
    gboolean show_text;         // gtk_progress_bar_set_show_text()
}progress_bar;

void set_ProgressBar_Start_Loading(progress_bar *pb, int max_value, void (*callback)(gdouble fraction, gpointer user_data), gpointer user_data);
void set_ProgressBar_Update_Progress(progress_bar *pb, int current_value, int max_value);
void set_ProgressBar_Stop_Loading(progress_bar *pb);

progress_bar* create_default_progress();

void set_ProgressBar_Size(progress_bar *pb,int width,int height);

void set_ProgressBar_Fraction(progress_bar *pb,gdouble fraction);

void set_ProgressBar_Text(progress_bar *pb,gchar *text);

void set_ProgressBar_Pulse_Text(progress_bar *pb,gchar *text);

void set_ProgressBar_Pulse(progress_bar *pb,gboolean pulse);

void set_ProgressBar_Inverted(progress_bar *pb,gboolean inverted);

void set_ProgressBar_Orientation(progress_bar *pb, GtkOrientation orientation);

void set_ProgressBar_Pulse_Step(progress_bar *pb,gdouble step);

void set_ProgressBar_Ellipsize(progress_bar *pb,gboolean ellipsize);

void set_ProgressBar_Show_Text(progress_bar *pb,gboolean show_text);

void set_ProgressBar_Animate(progress_bar *pb,gdouble target_fraction,guint duration_ms);

static guint pulse_timeout_id = 0;

static gboolean pulse_timeout_callback(gpointer data);

void set_ProgressBar_Start_Pulsing(progress_bar *pb,guint interval_ms);

void set_ProgressBar_Stop_Pulsing(progress_bar *pb);

void set_ProgressBar_Increment(progress_bar *pb,gdouble increment);
/*---------- End Progress Bar -------------*/


/*---------- Gestion de Spinner -----------*/
typedef struct spin {
    GtkWidget *container;  // GtkBox container
    GtkWidget *spinner;    // The spinner widget
    GtkWidget *label;      // Optional label
    gboolean active;       // gtk_spinner_start() / gtk_spinner_stop()
    gint speed;            // speed of animation (unused in GTK, kept for compatibility)
    gchar *text;           // optional label text
    gboolean spinning;     // state
} spinner;

spinner* create_default_spinner();

void set_Spinner_Text(spinner *spin, gchar *text);

void set_Spinner_Active(spinner *spin, gboolean active);

void set_Spinner_Speed(spinner *spin, gint speed);

void set_Spinner_Spinning(spinner *spin, gboolean spinning);

void set_Spinner_Size(spinner *spin, int width, int height);

// Get the container widget (to add to header bar/window)
GtkWidget* get_spinner_widget(spinner *spin);

/*---------- End of Spinner ----------*/

/*---------- Gestion Image -----------*/
typedef struct im{
    GtkWidget *image;
    int reqsize[2];
    info *file_name;        // gtk_image_new_from_file ()
    info *signal;
    info *animation_file;   // gtk_image_new_from_animation () et gdk_pixbuf_animation_new_from_file()
    info *icon_name;        // gtk_image_new_from_icon_name ()
    GtkIconSize icon_siz;
    int pixel_size;         // gtk_image_set_pixel_size ()
} image;

image* create_default_image();

void set_Image_Size(image *im, int width, int height);

void set_Image_File_Name(image *im, gchar *file_name);

void set_Image_Signal(image *im, gchar *signal);

void set_Image_Animation_File(image *im, gchar *file_name);

void set_Image_Position(image *im, gchar *position);

void set_Image_Border_Radius(image *im, gint radius);

void set_Image_Pixel_Size(image *im, gint size);

void set_Image_Border_Width(image *im, gint width);

void set_Image_Border_Color(image *im, gchar *color);
/*---------- End of Image ----------*/


/*---------- Gestion radio button ----------*/
typedef struct radbtn
{
    GtkWidget *radio_button;
    info *label;                    // gtk_radio_button_new_with_label()
    info *label_with_mnemonic;      // gtk_radio_button_new_with_mnemonic ()
    gboolean main_rdb;              // pour savoir que le radio button est le pere
    gboolean mode;                  // gtk_toggle_button_set_mode()
    // gtk_radio_button_get_group ()
} radio_button;

radio_button* create_default_radio_button();

void set_RadioButton_Size(radio_button *rdb, int width, int height);

void set_RadioButton_Text(radio_button *rdb, gchar *text);

void set_RadioButton_Mode(radio_button *rdb, gboolean mode);

void set_RadioButton_Main_RadioButton(radio_button *rdb, gboolean main_rdb);

void set_RadioButton_Position(radio_button *rdb, gchar *position);

void set_RadioButton_Active(radio_button *rdb, gboolean active);

gboolean get_RadioButton_Active(radio_button *rdb);

void set_RadioButton_Signal(radio_button *rdb, const gchar *signal, 
                            void (*callback)(GtkWidget *widget, gpointer user_data), 
                            gpointer user_data);

void set_RadioButton_Background_Color(radio_button *rdb, const gchar *color);

void set_RadioButton_Color(radio_button *rdb, const gchar *color);
/*---------- End of radio button ----------*/

/*---------- Gestion Check Button ----------*/
typedef struct chb
{
    GtkWidget *checkbutton;
    info *label;                    // gtk_check_button_new_with_label ()
    info *label_with_mnemonic;      // gtk_check_button_new_with_mnemonic ()
    gboolean mode;                  // gtk_toggle_button_set_mode()
    gboolean active;                // current state
    gboolean inconsistent;          // gtk_check_button_set_inconsistent()
    gboolean draw_indicator;        // gtk_check_button_set_draw_indicator()
} check_button;

check_button* create_default_check_button();

void set_CheckButton_Text(check_button *chb, gchar *text);

void set_CheckButton_Size(check_button *chb, int width, int height);

void set_CheckButton_Position(check_button *chb, gchar *position);

void set_CheckButton_Active(check_button *chb, gboolean active);

gboolean get_CheckButton_Active(check_button *chb);

void set_CheckButton_Mode(check_button *chb, gboolean mode);

void set_CheckButton_Inconsistent(check_button *chb, gboolean inconsistent);

void set_CheckButton_Draw_Indicator(check_button *chb, gboolean draw_indicator);

void set_CheckButton_Signal(check_button *chb, const gchar *signal, 
                            void (*callback)(GtkWidget *widget, gpointer user_data), 
                            gpointer user_data);

void set_CheckButton_Background_Color(check_button *chb, const gchar *color);

void set_CheckButton_Color(check_button *chb, const gchar *color);

void set_CheckButton_Font_Family(check_button *chb, const gchar *font_family);

void set_CheckButton_Label_Style(check_button *chb, const gchar *style);
/*---------- End of Check Button ----------*/


/*----------- Gestion Toggle Button ----------*/
typedef struct tgb{
    GtkWidget *toggle_button;
    info *label;                    // gtk_toggle_button_new_with_label ()
    info *label_with_mnemonic;      // gtk_toggle_button_new_with_mnemonic ()
    gboolean mode;                  // gtk_toggle_button_set_mode()
    gboolean inconsistent;          // gtk_toggle_button_set_inconsistent()
    gboolean active;                // current state
} toggle_button;

toggle_button* create_default_toggle_button();

void set_ToggleButton_Text(toggle_button *tgb, gchar *text);

void set_ToggleButton_Size(toggle_button *tgb, int width, int height);

void set_ToggleButton_Position(toggle_button *tgb, gchar *position);

void set_ToggleButton_Active(toggle_button *tgb, gboolean active);

gboolean get_ToggleButton_Active(toggle_button *tgb);

void set_ToggleButton_Mode(toggle_button *tgb, gboolean mode);

void set_ToggleButton_Inconsistent(toggle_button *tgb, gboolean inconsistent);

void set_ToggleButton_Signal(toggle_button *tgb, const gchar *signal, 
                             void (*callback)(GtkWidget *widget, gpointer user_data), 
                             gpointer user_data);

void set_ToggleButton_Background_Color(toggle_button *tgb, const gchar *color);

void set_ToggleButton_Color(toggle_button *tgb, const gchar *color);

void set_ToggleButton_Label_Style(toggle_button *tgb, const gchar *style);

void set_ToggleButton_Font_Family(toggle_button *tgb, const gchar *font_family);

void set_ToggleButton_Border_Width(toggle_button *tgb, gint width);

void set_ToggleButton_Border_Color(toggle_button *tgb, const gchar *color);

void set_ToggleButton_Border_Radius(toggle_button *tgb, gint radius);

void set_ToggleButton_Active_Color(toggle_button *tgb, const gchar *color);

void set_ToggleButton_Inactive_Color(toggle_button *tgb, const gchar *color);

void toggle_ToggleButton(toggle_button *tgb);

/*----------- End of Toggle Button ----------*/

/*----------- Gestion Link Button ----------*/
typedef struct linb
{
    GtkWidget *link_button;
    info *label;                    // gtk_link_button_new_with_label ()
    info *url;                      // gtk_link_button_set_uri ()
    gboolean visited;               // gtk_link_button_set_visited ()
    gchar *color;                   // link color
    gchar *visited_color;           // visited link color
    gboolean underline;             // underline on hover
} link_button;

link_button* create_default_link_button();

void set_LinkButton_Text(link_button *lnb, gchar *text);

void set_LinkButton_Url(link_button *lnb, gchar *url);

void set_LinkButton_Size(link_button *lnb, int width, int height);

void set_LinkButton_Position(link_button *lnb, gchar *position);

void set_LinkButton_Visited(link_button *lnb, gboolean visited);

gboolean get_LinkButton_Visited(link_button *lnb);

void set_LinkButton_Color(link_button *lnb, const gchar *color);

void set_LinkButton_Visited_Color(link_button *lnb, const gchar *color);

void set_LinkButton_Underline(link_button *lnb, gboolean underline);

void set_LinkButton_Signal(link_button *lnb, const gchar *signal, 
                           void (*callback)(GtkWidget *widget, gpointer user_data), 
                           gpointer user_data);

void set_LinkButton_Background_Color(link_button *lnb, const gchar *color);

void set_LinkButton_Font_Family(link_button *lnb, const gchar *font_family);

void set_LinkButton_Label_Style(link_button *lnb, const gchar *style);

void set_LinkButton_Border_Width(link_button *lnb, gint width);

void set_LinkButton_Border_Color(link_button *lnb, const gchar *color);

void set_LinkButton_Border_Radius(link_button *lnb, gint radius);

void set_LinkButton_Cursor(link_button *lnb, const gchar *cursor_type);

void open_LinkButton_Url(link_button *lnb);
/*----------- End of Link Button ----------*/



/*----------- Gestion Menu Button ----------*/
typedef struct mnb{
    GtkWidget *menu_button;
    GtkWidget *popup_menu;          // Popup menu widget
    GtkWidget *popover;             // Popover widget
    GtkArrowType direction;         // gtk_menu_button_set_direction ()
    GtkWidget *align_widget;        // gtk_menu_button_set_align_widget ()
    gchar *label;                   // Button label
    gchar *icon_name;               // Icon name
    GtkWidget *image;               // Custom image widget
    gboolean use_popover;           // TRUE for popover, FALSE for popup menu
} menu_button;

menu_button* create_default_menu_button();

void set_MenuButton_Label(menu_button *mnb, gchar *label);

void set_MenuButton_Icon(menu_button *mnb, gchar *icon_name);

void set_MenuButton_Size(menu_button *mnb, int width, int height);

void set_MenuButton_Position(menu_button *mnb, gchar *position);

void set_MenuButton_Direction(menu_button *mnb, GtkArrowType direction);

void set_MenuButton_AlignWidget(menu_button *mnb, GtkWidget *widget);

void set_MenuButton_Popup_Menu(menu_button *mnb, GtkWidget *menu);

void set_MenuButton_Popover(menu_button *mnb, GtkWidget *popover);

/*----------- Gestion Submenu ----------*/
typedef struct submenu {
    GtkWidget *menu;           // The menu widget
    GtkWidget *parent_item;    // Parent menu item (if attached to a menu)
    GSList *radio_group;       // For radio menu items
} submenu;

submenu* create_submenu();

void add_Submenu_Item(submenu *sm, const gchar *label, 
                      void (*callback)(GtkWidget *widget, gpointer user_data), 
                      gpointer user_data);

void add_Submenu_Item_With_Icon(submenu *sm, const gchar *label, const gchar *icon_name,
                                void (*callback)(GtkWidget *widget, gpointer user_data), 
                                gpointer user_data);

void add_Submenu_Check_Item(submenu *sm, const gchar *label, gboolean active,
                            void (*callback)(GtkWidget *widget, gpointer user_data), 
                            gpointer user_data);

void add_Submenu_Radio_Item(submenu *sm, const gchar *label, gboolean active,
                            void (*callback)(GtkWidget *widget, gpointer user_data), 
                            gpointer user_data);

void add_Submenu_Separator(submenu *sm);

void add_Submenu_Submenu(submenu *sm, const gchar *label, submenu *sub_sm);

void clear_Submenu(submenu *sm);

GtkWidget* get_Submenu_Widget(submenu *sm);

void set_Submenu_Item_Enabled(submenu *sm, int item_index, gboolean enabled);

void set_Submenu_Item_Label(submenu *sm, int item_index, const gchar *label);

void show_Submenu(submenu *sm);

void hide_Submenu(submenu *sm);

void free_submenu(submenu *sm);

/*----------- End of Gestion Submenu ----------*/


void add_MenuItem_To_Menu(menu_button *mnb, const gchar *label, 
                          void (*callback)(GtkWidget *widget, gpointer user_data), 
                          gpointer user_data);

void add_MenuItem_With_Icon(menu_button *mnb, const gchar *label, const gchar *icon_name,
                            void (*callback)(GtkWidget *widget, gpointer user_data), 
                            gpointer user_data);

void add_CheckMenuItem_To_Menu(menu_button *mnb, const gchar *label, gboolean active,
                               void (*callback)(GtkWidget *widget, gpointer user_data), 
                               gpointer user_data);

void add_RadioMenuItem_To_Menu(menu_button *mnb, const gchar *label, GSList **group,
                               void (*callback)(GtkWidget *widget, gpointer user_data), 
                               gpointer user_data);

void add_Separator_To_Menu(menu_button *mnb);

void add_Submenu_To_Menu(menu_button *mnb, const gchar *label, submenu *submenu);

void set_MenuButton_Background_Color(menu_button *mnb, const gchar *color);

void set_MenuButton_Color(menu_button *mnb, const gchar *color);

void set_MenuButton_Font_Family(menu_button *mnb, const gchar *font_family);

void set_MenuButton_Label_Style(menu_button *mnb, const gchar *style);

void set_MenuButton_Border_Radius(menu_button *mnb, gint radius);

void clear_Menu(menu_button *mnb);

void set_MenuButton_signal(menu_button *mnb, const gchar *signal, void (*callback)(GtkWidget *widget, gpointer user_data), gpointer user_data);

//void add_Submenu_To_Menu_Button(menu_button *mnb, const gchar *label, submenu *sm);
/*----------- End of Gestion Menu ----------*/


/*----------- Gestion Headbar Menu ----------*/

/*----------- Gestion Header Bar Menu ----------*/
typedef struct hbmenu {
    GtkWidget *menu_button;      // The menu button
    menu_button *menu;           // Menu structure
    submenu *file_menu;          // File submenu
    submenu *edit_menu;          // Edit submenu
    submenu *view_menu;          // View submenu
    submenu *help_menu;          // Help submenu
    gchar *title;                // Menu button title
    gchar *icon_name;            // Menu button icon
} headerbar_menu;

headerbar_menu* create_default_headerbar_menu();

void set_HeaderBarMenu_Title(headerbar_menu *hbm, gchar *title);

void set_HeaderBarMenu_Icon(headerbar_menu *hbm, gchar *icon_name);

void set_HeaderBarMenu_Size(headerbar_menu *hbm, int width, int height);

void add_FileMenu_Item(headerbar_menu *hbm, const gchar *label, 
                       void (*callback)(GtkWidget *widget, gpointer user_data), 
                       gpointer user_data);

void add_FileMenu_Item_With_Icon(headerbar_menu *hbm, const gchar *label, const gchar *icon_name,
                                 void (*callback)(GtkWidget *widget, gpointer user_data), 
                                 gpointer user_data);

void add_FileMenu_Check_Item(headerbar_menu *hbm, const gchar *label, gboolean active,
                             void (*callback)(GtkWidget *widget, gpointer user_data), 
                             gpointer user_data);

void add_FileMenu_Radio_Item(headerbar_menu *hbm, const gchar *label, gboolean active,
                             void (*callback)(GtkWidget *widget, gpointer user_data), 
                             gpointer user_data);

void add_FileMenu_Separator(headerbar_menu *hbm);

void add_FileMenu_Submenu(headerbar_menu *hbm, const gchar *label, submenu *sub_sm);

void add_EditMenu_Item(headerbar_menu *hbm, const gchar *label, 
                       void (*callback)(GtkWidget *widget, gpointer user_data), 
                       gpointer user_data);

void add_EditMenu_Item_With_Icon(headerbar_menu *hbm, const gchar *label, const gchar *icon_name,
                                 void (*callback)(GtkWidget *widget, gpointer user_data), 
                                 gpointer user_data);

void add_EditMenu_Check_Item(headerbar_menu *hbm, const gchar *label, gboolean active,
                             void (*callback)(GtkWidget *widget, gpointer user_data), 
                             gpointer user_data);

void add_EditMenu_Separator(headerbar_menu *hbm);

void add_ViewMenu_Item(headerbar_menu *hbm, const gchar *label, 
                       void (*callback)(GtkWidget *widget, gpointer user_data), 
                       gpointer user_data);

void add_ViewMenu_Check_Item(headerbar_menu *hbm, const gchar *label, gboolean active,
                             void (*callback)(GtkWidget *widget, gpointer user_data), 
                             gpointer user_data);

void add_ViewMenu_Radio_Item(headerbar_menu *hbm, const gchar *label, gboolean active,
                             void (*callback)(GtkWidget *widget, gpointer user_data), 
                             gpointer user_data);

void add_ViewMenu_Separator(headerbar_menu *hbm);

void add_HelpMenu_Item(headerbar_menu *hbm, const gchar *label, 
                       void (*callback)(GtkWidget *widget, gpointer user_data), 
                       gpointer user_data);

void add_HelpMenu_Item_With_Icon(headerbar_menu *hbm, const gchar *label, const gchar *icon_name,
                                 void (*callback)(GtkWidget *widget, gpointer user_data), 
                                 gpointer user_data);

void add_HelpMenu_Separator(headerbar_menu *hbm);

void add_Custom_Menu(headerbar_menu *hbm, const gchar *menu_name, submenu *custom_menu);

void set_HeaderBarMenu_Background_Color(headerbar_menu *hbm, const gchar *color);

void set_HeaderBarMenu_Color(headerbar_menu *hbm, const gchar *color);

void set_HeaderBarMenu_Font_Family(headerbar_menu *hbm, const gchar *font_family);

void set_HeaderBarMenu_Label_Style(headerbar_menu *hbm, const gchar *style);

void set_HeaderBarMenu_Border_Radius(headerbar_menu *hbm, gint radius);

void set_HeaderBarMenu_Direction(headerbar_menu *hbm, GtkArrowType direction);

void Add_HeaderBarMenu_To_HeaderBar_Start(header_bar *hdb, headerbar_menu *hbm);

void Add_HeaderBarMenu_To_HeaderBar_End(header_bar *hdb, headerbar_menu *hbm);

GtkWidget* get_HeaderBarMenu_Widget(headerbar_menu *hbm);

void free_headerbar_menu(headerbar_menu *hbm);
/*---------------- End Header Bar Menu ----------------*/


/*---------------- Traditional Header Bar ----------------*/


/*----------- Gestion Menu Bar (Traditional) ----------*/
typedef struct tradmenu {
    GtkWidget *menu_bar;
    GtkWidget *file_menu;
    GtkWidget *edit_menu;
    GtkWidget *view_menu;
    GtkWidget *help_menu;
    GSList *radio_group_file;
    GSList *radio_group_edit;
    GSList *radio_group_view;
    GSList *submenu_radio_group;
} tradmenu;

/*----------- Core Functions ----------*/
tradmenu* tradmenu_new(void);
void tradmenu_add_item(tradmenu *tm, const char *menu, const char *label, void (*cb)());
void tradmenu_add_item_icon(tradmenu *tm, const char *menu, const char *label, const char *icon, void (*cb)());
void tradmenu_add_check(tradmenu *tm, const char *menu, const char *label, int active, void (*cb)());
void tradmenu_add_radio(tradmenu *tm, const char *menu, const char *label, int active, void (*cb)());
void tradmenu_add_sep(tradmenu *tm, const char *menu);
void tradmenu_add_sub(tradmenu *tm, const char *menu, const char *label, tradmenu *sub);
void tradmenu_set_style(tradmenu *tm, const char *bg, const char *text, const char *font);
void tradmenu_attach(tradmenu *tm, window *window);

/*----------- Submenu Functions ----------*/
tradmenu* tradmenu_submenu_new(void);
void tradmenu_sub_add_item(tradmenu *sub, const char *label, void (*cb)());
void tradmenu_sub_add_item_icon(tradmenu *sub, const char *label, const char *icon, void (*cb)());
void tradmenu_sub_add_check(tradmenu *sub, const char *label, int active, void (*cb)());
void tradmenu_sub_add_radio(tradmenu *sub, const char *label, int active, void (*cb)());
void tradmenu_sub_add_sep(tradmenu *sub);
void Add_Tradmenu_To_Window(window *wn_info, tradmenu *tm);
/*----------- Helper Functions ----------*/
GtkWidget* tradmenu_get_widget(tradmenu *tm);
void tradmenu_free(tradmenu *tm);
/*---------------- End Menu Bar (Traditional) ----------------*/



/*---------------- Boxes ----------------*/
/*----------- Gestion Box ----------*/
typedef struct bx {
    GtkWidget *box;
    GtkOrientation orientation;
    int spacing;
    gboolean homogeneous;
    gboolean expand;
    gboolean fill;
    guint padding;
} box;

// Core functions
box* create_box(GtkOrientation orientation, int spacing, gboolean homogeneous);
box* create_hbox(int spacing, gboolean homogeneous);
box* create_vbox(int spacing, gboolean homogeneous);

void set_Box_Size(box *bx, int width, int height);
void set_Box_Spacing(box *bx, int spacing);
void set_Box_Homogeneous(box *bx, gboolean homogeneous);
void set_Box_Orientation(box *bx, GtkOrientation orientation);
void set_Box_Border_Width(box *bx, int border_width);
void set_Box_Background_Color(box *bx, const gchar *color);
void set_Box_Margin(box *bx, int top, int bottom, int left, int right);
void set_Box_Margin_All(box *bx, int margin);
void set_Box_Expand(box *bx, gboolean expand);
void set_Box_Fill(box *bx, gboolean fill);
void set_Box_Padding(box *bx, guint padding);
void set_Box_Visible(box *bx, gboolean visible);
void set_Box_Sensitive(box *bx, gboolean sensitive);

// Add widgets to box
void add_To_Box(box *bx, GtkWidget *widget);
void add_To_Box_With_Properties(box *bx, GtkWidget *widget, gboolean expand, gboolean fill, guint padding);
void add_Button_To_Box(box *bx, button *btn);
void add_Label_To_Box(box *bx, label *lb);
void add_ProgressBar_To_Box(box *bx, progress_bar *pb);
void add_Spinner_To_Box(box *bx, spinner *spin);
void add_Image_To_Box(box *bx, image *im);
void add_RadioButton_To_Box(box *bx, radio_button *rdb);
void add_CheckButton_To_Box(box *bx, check_button *chb);
void add_ToggleButton_To_Box(box *bx, toggle_button *tgb);
void add_LinkButton_To_Box(box *bx, link_button *lnb);
void add_MenuButton_To_Box(box *bx, menu_button *mnb);
void add_Box_To_Box(box *parent, box *child);
void add_Tradmenu_To_Box(box *bx, tradmenu *tm);

// Remove widgets
void remove_From_Box(box *bx, GtkWidget *widget);
void clear_Box(box *bx);

// Get functions
GtkWidget* get_Box_Widget(box *bx);
int get_Box_Spacing(box *bx);
gboolean get_Box_Homogeneous(box *bx);
GtkOrientation get_Box_Orientation(box *bx);

// Container functions
void add_Box_To_Window(window *wn, box *bx);
void add_Box_To_HeaderBar_Start(header_bar *hdb, box *bx);
void add_Box_To_HeaderBar_End(header_bar *hdb, box *bx);
void add_Box_To_Box(box *parent, box *child);

// Free
void free_box(box *bx);


typedef struct entry {
    GtkWidget *entry;
    gchar *text;                   // gtk_entry_set_text()
    gchar *placeholder_text;       // gtk_entry_set_placeholder_text()
    gboolean visibility;           // gtk_entry_set_visibility()
    gboolean editable;             // gtk_entry_set_editable()
    gboolean has_frame;            // gtk_entry_set_has_frame()
    gboolean primary_icon_visible; // gtk_entry_set_primary_icon_visible()
    gboolean secondary_icon_visible;// gtk_entry_set_secondary_icon_visible()
} entry;

void Closing_Actual_Window(window *wn);
gboolean on_child_delete(GtkWidget *widget, GdkEvent *event, gpointer data);

void set_Entry_Text(entry *en, gchar *text);
void set_Entry_Placeholder_Text(entry *en, gchar *placeholder_text);
void set_Entry_Visibility(entry *en, gboolean visibility);
void set_Entry_Editable(entry *en, gboolean editable);
void set_Entry_Has_Frame(entry *en, gboolean has_frame);
void set_Entry_Primary_Icon_Visible(entry *en, gboolean visible);
void set_Entry_Secondary_Icon_Visible(entry *en, gboolean visible);
void set_Entry_Size(entry *en, int width, int height);
void set_Entry_Background_Color(entry *en, const gchar *color);
void set_Entry_Color(entry *en, const gchar *color);
void set_Entry_Font_Family(entry *en, const gchar *font_family);
void set_Entry_Label_Style(entry *en, const gchar *style);
void set_Entry_Border_Width(entry *en, gint width); // gtk_entry_set_border_width()
void set_Entry_Margin(entry *en, int top, int bottom, int left, int right);
void set_Entry_Margin_All(entry *en, int margin);
void set_Entry_Signal(entry *en, const gchar *signal, void (*callback)(GtkWidget *widget, gpointer user_data), gpointer user_data);
void add_Entry_To_Box(box *bx, entry *en);
void add_Entry_To_Window(window *wn_info, entry *en);
void add_Entry_To_HeaderBar_Start(header_bar *hdb, entry *en);
void add_Entry_To_HeaderBar_End(header_bar *hdb, entry *en);
void free_entry(entry *en);


/* ----- Add To Containers Types -----*/

void Add_Button_To_Window(window *wn_info, button *btn);// cette fonction sert a ajouter un widget a une fenetre

void Add_Button_To_HeaderBar_Start(header_bar *hdb, button *btn);

void Add_Button_To_HeaderBar_End(header_bar *hdb, button *btn);

void Add_HeaderBar_To_Window(window *wn_info, header_bar *hdb);

void Add_Label_To_Window(window *wn_info, label *lb);

void Add_Label_To_HeaderBar_Start(header_bar *hdb, label *lb);

void Add_Label_To_HeaderBar_End(header_bar *hdb, label *lb);

void Add_ProgressBar_To_Window(window *wn_info, progress_bar *pb);

void Add_ProgressBar_To_HeaderBar_Start(header_bar *hdb, progress_bar *pb);

void Add_ProgressBar_To_HeaderBar_End(header_bar *hdb, progress_bar *pb);

void Add_Spinner_To_Window(window *wn_info, spinner *spin);

void Add_Spinner_To_HeaderBar_Start(header_bar *hdb, spinner *spin);

void Add_Spinner_To_HeaderBar_End(header_bar *hdb, spinner *spin);

void Add_Image_To_Window(window *wn_info, image *im);

void Add_Image_To_HeaderBar_Start(header_bar *hdb, image *im);

void Add_Image_To_HeaderBar_End(header_bar *hdb, image *im);

void Add_RadioButton_To_Window(window *wn_info, radio_button *rdb);

void Add_RadioButton_To_HeaderBar_Start(header_bar *hdb, radio_button *rdb);

void Add_RadioButton_To_HeaderBar_End(header_bar *hdb, radio_button *rdb);

void Add_CheckButton_To_Window(window *wn_info, check_button *chb);

void Add_CheckButton_To_HeaderBar_Start(header_bar *hdb, check_button *chb);

void Add_CheckButton_To_HeaderBar_End(header_bar *hdb, check_button *chb);

void Add_ToggleButton_To_Window(window *wn_info, toggle_button *tgb);

void Add_ToggleButton_To_HeaderBar_Start(header_bar *hdb, toggle_button *tgb);

void Add_ToggleButton_To_HeaderBar_End(header_bar *hdb, toggle_button *tgb);

void Add_LinkButton_To_Window(window *wn_info, link_button *lnb);

void Add_LinkButton_To_HeaderBar_Start(header_bar *hdb, link_button *lnb);

void Add_LinkButton_To_HeaderBar_End(header_bar *hdb, link_button *lnb);

void Add_MenuButton_To_Window(window *wn_info, menu_button *mnb);

void Add_MenuButton_To_HeaderBar_Start(header_bar *hdb, menu_button *mnb);

void Add_MenuButton_To_HeaderBar_End(header_bar *hdb, menu_button *mnb);

void Add_Tradmenu_To_HeaderBar(header_bar *hdb, tradmenu *tm);
/* ----- End of Add To Containers Types -----*/