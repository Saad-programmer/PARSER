#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structures.h"

/*----------- Global Variables ----------*/
static GtkWidget *file_chooser_dialog = NULL;
static window *main_window = NULL;
static window *dialog_window = NULL;
static window *image_window = NULL;

/*----------- Callback Functions ----------*/

// Callback when image is selected from file chooser
void on_image_selected_for_background(GtkDialog *dialog, gint response_id, gpointer user_data) {
    if (response_id == GTK_RESPONSE_ACCEPT) {
        GtkFileChooser *chooser = GTK_FILE_CHOOSER(dialog);
        char *filename = gtk_file_chooser_get_filename(chooser);
        
        if (filename) {
            // Create new window with the image as background
            image_window = create_default_window();
            set_Window_Title(image_window, "Image Background Window");
            set_Window_Width(image_window, 600);
            set_Window_Height(image_window, 400);
            set_Window_Background_Image(image_window, filename);
            set_Window_Resizable(image_window, TRUE);
            
            // Add a label on top
            label *info_label = create_default_label();
            set_Label_Text(info_label, "Your selected image as background!");
            set_Label_Color(info_label, "white");
            set_Label_Font_Family(info_label, "Arial");
            set_Label_Style(info_label, "bold");
            set_Label_Size(info_label, 400, 50);
            set_Label_Background_Color(info_label, "rgba(0,0,0,0.5)");
            Add_Label_To_Window(image_window, info_label);
            
            // Add close button
            button *close_btn = create_default_button();
            set_Button_Label(close_btn, "Close");
            set_Button_Background_Color(close_btn, "#e74c3c");
            set_Button_Size(close_btn, 100, 40);
            set_Button_Signal_Data(close_btn, "clicked", ProgramEnd, NULL);
            Add_Button_To_Window(image_window, close_btn);
            
            Closing_Window(image_window);
            DisplayWindow(image_window);
            
            g_free(filename);
        }
    }
    
    gtk_widget_destroy(GTK_WIDGET(dialog));
    file_chooser_dialog = NULL;
}

// Function to show file chooser for image
void show_image_chooser_for_background() {
    if (file_chooser_dialog != NULL) {
        gtk_window_present(GTK_WINDOW(file_chooser_dialog));
        return;
    }
    
    file_chooser_dialog = gtk_file_chooser_dialog_new(
        "Select an Image for Background",
        NULL,
        GTK_FILE_CHOOSER_ACTION_OPEN,
        "_Cancel", GTK_RESPONSE_CANCEL,
        "_Open", GTK_RESPONSE_ACCEPT,
        NULL
    );
    
    // Add image filters
    GtkFileFilter *filter = gtk_file_filter_new();
    gtk_file_filter_set_name(filter, "Image Files");
    gtk_file_filter_add_pixbuf_formats(filter);
    gtk_file_chooser_add_filter(GTK_FILE_CHOOSER(file_chooser_dialog), filter);
    
    GtkFileFilter *all_filter = gtk_file_filter_new();
    gtk_file_filter_set_name(all_filter, "All Files");
    gtk_file_filter_add_pattern(all_filter, "*");
    gtk_file_chooser_add_filter(GTK_FILE_CHOOSER(file_chooser_dialog), all_filter);
    
    g_signal_connect(file_chooser_dialog, "response", G_CALLBACK(on_image_selected_for_background), NULL);
    gtk_widget_show_all(file_chooser_dialog);
}

// OK button callback - creates dialog window
void on_ok_button_clicked(GtkWidget *w, gpointer user_data) {
    printf("OK button clicked - Creating dialog window\n");
    
    // Create dialog window
    dialog_window = create_default_window();
    set_Window_Title(dialog_window, "Image Display Option");
    set_Window_Width(dialog_window, 400);
    set_Window_Height(dialog_window, 200);
    set_Window_Background_Color(dialog_window, "#ecf0f1");
    set_Window_Modal(dialog_window, FALSE);
    set_Window_Resizable(dialog_window, FALSE);
    
    // Main container
    box *main_box = create_vbox(15, FALSE);
    set_Box_Margin_All(main_box, 20);
    
    // Question label
    label *question = create_default_label();
    set_Label_Text(question, "Do you want to display an image?");
    set_Label_Color(question, "#2c3e50");
    set_Label_Font_Family(question, "Arial");
    set_Label_Style(question, "bold");
    set_Label_Size(question, 300, 40);
    set_Label_Position(question, "center");
    add_Label_To_Box(main_box, question);
    
    // Button box
    box *button_box = create_hbox(15, FALSE);
    set_Box_Margin_All(button_box, 10);
    
    // Yes button
    button *yes_btn = create_default_button();
    set_Button_Label(yes_btn, "Yes");
    set_Button_Background_Color(yes_btn, "#2ecc71");
    set_Button_Size(yes_btn, 100, 40);
    set_Button_Signal_Data(yes_btn, "clicked", show_image_chooser_for_background, NULL);
    add_Button_To_Box(button_box, yes_btn);
    
    // No button
    button *no_btn = create_default_button();
    set_Button_Label(no_btn, "No");
    set_Button_Background_Color(no_btn, "#e74c3c");
    set_Button_Size(no_btn, 100, 40);
    set_Button_Signal_Data(no_btn, "clicked", ProgramEnd, NULL);
    add_Button_To_Box(button_box, no_btn);
    
    // Cancel button
    button *cancel_btn = create_default_button();
    set_Button_Label(cancel_btn, "Cancel");
    set_Button_Background_Color(cancel_btn, "#95a5a6");
    set_Button_Size(cancel_btn, 100, 40);
    set_Button_Signal_Data(cancel_btn, "clicked", ProgramEnd, NULL);
    add_Button_To_Box(button_box, cancel_btn);
    
    add_Box_To_Box(main_box, button_box);
    add_Box_To_Window(dialog_window, main_box);
    
    Closing_Window(dialog_window);
    DisplayWindow(dialog_window);
}

// Quit button callback
void on_quit_button_clicked(GtkWidget *w, gpointer user_data) {
    printf("Quit button clicked - Exiting application\n");
    ProgramEnd();
}

/*----------- Main Function - Creates the exact interface from the image ----------*/
int main(int argc, char *argv[]) {
    ProgramStart();
    
    // Create main window
    main_window = create_default_window();
    set_Window_Title(main_window, "Présentation ordinateur");
    set_Window_Width(main_window, 600);
    set_Window_Height(main_window, 650);
    set_Window_Background_Color(main_window, "#f5f5f5");
    set_Window_Resizable(main_window, TRUE);
    
    // Main container box
    box *main_box = create_vbox(10, FALSE);
    set_Box_Margin_All(main_box, 20);
    
    /*----------- Title Section ----------*/
    label *title = create_default_label();
    set_Label_Text(title, "Présentation ordinateur");
    set_Label_Color(title, "#2c3e50");
    set_Label_Font_Family(title, "Arial");
    set_Label_Style(title, "bold underline");
    set_Label_Size(title, 400, 40);
    set_Label_Position(title, "center");
    add_Label_To_Box(main_box, title);
    
    /*----------- Ordinateur Section ----------*/
    label *computer_title = create_default_label();
    set_Label_Text(computer_title, "Ordinateur");
    set_Label_Color(computer_title, "#34495e");
    set_Label_Font_Family(computer_title, "Arial");
    set_Label_Style(computer_title, "bold");
    set_Label_Size(computer_title, 300, 30);
    add_Label_To_Box(main_box, computer_title);
    
    // Check buttons for computer types
    check_button *portable = create_default_check_button();
    set_CheckButton_Text(portable, "Portable");
    set_CheckButton_Color(portable, "#2c3e50");
    add_CheckButton_To_Box(main_box, portable);
    
    check_button *ecouteur = create_default_check_button();
    set_CheckButton_Text(ecouteur, "Ecouteur");
    set_CheckButton_Color(ecouteur, "#2c3e50");
    add_CheckButton_To_Box(main_box, ecouteur);
    
    /*----------- La qualité de votre Ordinateur Section ----------*/
    label *quality_title = create_default_label();
    set_Label_Text(quality_title, "La qualité de votre Ordinateur");
    set_Label_Color(quality_title, "#34495e");
    set_Label_Font_Family(quality_title, "Arial");
    set_Label_Style(quality_title, "bold");
    set_Label_Size(quality_title, 300, 30);
    add_Label_To_Box(main_box, quality_title);
    
    // Radio buttons for quality
    radio_button *tres_bonne = create_default_radio_button();
    set_RadioButton_Text(tres_bonne, "Tres bonne");
    set_RadioButton_Color(tres_bonne, "#2c3e50");
    add_RadioButton_To_Box(main_box, tres_bonne);
    
    radio_button *moyenne = create_default_radio_button();
    set_RadioButton_Text(moyenne, "Moyenne");
    set_RadioButton_Color(moyenne, "#2c3e50");
    add_RadioButton_To_Box(main_box, moyenne);
    
    radio_button *faible = create_default_radio_button();
    set_RadioButton_Text(faible, "Faible");
    set_RadioButton_Color(faible, "#2c3e50");
    add_RadioButton_To_Box(main_box, faible);
    
    /*----------- Liste déroulante Section ----------*/
    label *brand_title = create_default_label();
    set_Label_Text(brand_title, "Liste déroulante");
    set_Label_Color(brand_title, "#34495e");
    set_Label_Font_Family(brand_title, "Arial");
    set_Label_Style(brand_title, "bold");
    set_Label_Size(brand_title, 300, 30);
    add_Label_To_Box(main_box, brand_title);
    
    label *brand_label = create_default_label();
    set_Label_Text(brand_label, "Choix de la marque ▼");
    set_Label_Color(brand_label, "#2c3e50");
    set_Label_Font_Family(brand_label, "Arial");
    set_Label_Size(brand_label, 200, 30);
    add_Label_To_Box(main_box, brand_label);
    
    /*----------- Son ergonomie Section ----------*/
    label *ergo_title = create_default_label();
    set_Label_Text(ergo_title, "Son ergonomie");
    set_Label_Color(ergo_title, "#34495e");
    set_Label_Font_Family(ergo_title, "Arial");
    set_Label_Style(ergo_title, "bold");
    set_Label_Size(ergo_title, 300, 30);
    add_Label_To_Box(main_box, ergo_title);
    
    // Check buttons for ergonomics
    check_button *convivialite = create_default_check_button();
    set_CheckButton_Text(convivialite, "Convivialité");
    set_CheckButton_Color(convivialite, "#2c3e50");
    add_CheckButton_To_Box(main_box, convivialite);
    
    check_button *interessant = create_default_check_button();
    set_CheckButton_Text(interessant, "Interessant");
    set_CheckButton_Color(interessant, "#2c3e50");
    add_CheckButton_To_Box(main_box, interessant);
    
    check_button *facile = create_default_check_button();
    set_CheckButton_Text(facile, "Facile à utiliser");
    set_CheckButton_Color(facile, "#2c3e50");
    add_CheckButton_To_Box(main_box, facile);
    
    check_button *optimiser = create_default_check_button();
    set_CheckButton_Text(optimiser, "Optimiser le travail");
    set_CheckButton_Color(optimiser, "#2c3e50");
    add_CheckButton_To_Box(main_box, optimiser);
    
    /*----------- Utilisation de votre Ordinateur Section ----------*/
    label *usage_title = create_default_label();
    set_Label_Text(usage_title, "Utilisation de votre Ordinateur");
    set_Label_Color(usage_title, "#34495e");
    set_Label_Font_Family(usage_title, "Arial");
    set_Label_Style(usage_title, "bold");
    set_Label_Size(usage_title, 300, 30);
    add_Label_To_Box(main_box, usage_title);
    
    // Radio buttons for usage (with checked on "Tres bonne")
    radio_button *usage_tres_bonne = create_default_radio_button();
    set_RadioButton_Text(usage_tres_bonne, "Tres bonne");
    set_RadioButton_Active(usage_tres_bonne, TRUE);  // This one is checked by default
    set_RadioButton_Color(usage_tres_bonne, "#2c3e50");
    add_RadioButton_To_Box(main_box, usage_tres_bonne);
    
    radio_button *usage_moyenne = create_default_radio_button();
    set_RadioButton_Text(usage_moyenne, "Moyenne");
    set_RadioButton_Color(usage_moyenne, "#2c3e50");
    add_RadioButton_To_Box(main_box, usage_moyenne);
    
    radio_button *usage_faible = create_default_radio_button();
    set_RadioButton_Text(usage_faible, "Faible");
    set_RadioButton_Color(usage_faible, "#2c3e50");
    add_RadioButton_To_Box(main_box, usage_faible);
    
    /*----------- Voulez-vous afficher une image ? Section ----------*/
    label *image_question = create_default_label();
    set_Label_Text(image_question, "Voulez-vous afficher une image ?");
    set_Label_Color(image_question, "#34495e");
    set_Label_Font_Family(image_question, "Arial");
    set_Label_Style(image_question, "bold");
    set_Label_Size(image_question, 300, 30);
    add_Label_To_Box(main_box, image_question);
    
    // Button box for Oui/Non/Annuler
    box *image_button_box = create_hbox(15, FALSE);
    set_Box_Margin_All(image_button_box, 10);
    
    button *oui_btn = create_default_button();
    set_Button_Label(oui_btn, "Oui");
    set_Button_Background_Color(oui_btn, "#2ecc71");
    set_Button_Size(oui_btn, 100, 35);
    set_Button_Signal_Data(oui_btn, "clicked", show_image_chooser_for_background, NULL);
    add_Button_To_Box(image_button_box, oui_btn);
    
    button *non_btn = create_default_button();
    set_Button_Label(non_btn, "Non");
    set_Button_Background_Color(non_btn, "#e74c3c");
    set_Button_Size(non_btn, 100, 35);
    add_Button_To_Box(image_button_box, non_btn);
    
    button *annuler_btn = create_default_button();
    set_Button_Label(annuler_btn, "Annuler");
    set_Button_Background_Color(annuler_btn, "#95a5a6");
    set_Button_Size(annuler_btn, 100, 35);
    add_Button_To_Box(image_button_box, annuler_btn);
    
    add_Box_To_Box(main_box, image_button_box);
    
    /*----------- Separator ----------*/
    label *separator = create_default_label();
    set_Label_Text(separator, "─────────────────────────────────────────────");
    set_Label_Color(separator, "#bdc3c7");
    add_Label_To_Box(main_box, separator);
    
    /*----------- OK and Quit Buttons ----------*/
    box *action_button_box = create_hbox(15, FALSE);
    set_Box_Margin_All(action_button_box, 10);
    
    button *ok_btn = create_default_button();
    set_Button_Label(ok_btn, "Ok");
    set_Button_Background_Color(ok_btn, "#3498db");
    set_Button_Size(ok_btn, 150, 45);
    set_Button_Signal_Data(ok_btn, "clicked", on_ok_button_clicked, NULL);
    add_Button_To_Box(action_button_box, ok_btn);
    
    button *quit_btn = create_default_button();
    set_Button_Label(quit_btn, "Quitte");
    set_Button_Background_Color(quit_btn, "#e74c3c");
    set_Button_Size(quit_btn, 150, 45);
    set_Button_Signal_Data(quit_btn, "clicked", on_quit_button_clicked, NULL);
    add_Button_To_Box(action_button_box, quit_btn);
    
    add_Box_To_Box(main_box, action_button_box);
    
    // Add main box to window
    add_Box_To_Window(main_window, main_box);
    
    // Set up window closing - when main window is closed, exit the application
    g_signal_connect(main_window->win, "destroy", G_CALLBACK(ProgramEnd), NULL);
    
    // Display main window
    DisplayWindow(main_window);
    
    // Start GTK main loop
    MainStart();
    
    // Cleanup
    free_box(main_box);
    
    return 0;
}