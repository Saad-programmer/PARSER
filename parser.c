/**
 * parser.c - GTK3 UI Parser
 * 
 * This parser reads an HTML-like markup file and generates GTK3 widgets
 * using the existing framework functions and structs.
 * 
 * Usage: ./parser input.ui [output.c]
 * 
 * Input format example:
 * <window title="My App" width="800" height="600" bg-color="#2c3e50">
 *     <vbox spacing="10" margin="20">
 *         <label text="Welcome" color="#3498db" style="bold" font="Arial" size="24,12"/>
 *         <button label="Click Me" bg-color="#e74c3c" size="120,40" signal="clicked:on_click"/>
 *         <hbox spacing="5">
 *             <button label="OK" bg-color="#2ecc71"/>
 *             <button label="Cancel" bg-color="#e74c3c"/>
 *         </hbox>
 *     </vbox>
 * </window>
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <gtk/gtk.h>

/*---------------------------------------------------------------------------
 * Data Structures for Parser
 *---------------------------------------------------------------------------*/

typedef struct Attribute {
    char *name;
    char *value;
    struct Attribute *next;
} Attribute;

typedef struct Element {
    char *tag;
    Attribute *attrs;
    struct Element *parent;
    struct Element *children;
    struct Element *next;
    char *text_content;
} Element;

typedef struct CallbackInfo {
    char *widget_id;
    char *signal;
    char *callback_name;
    struct CallbackInfo *next;
} CallbackInfo;

/*---------------------------------------------------------------------------
 * Memory Management Helpers
 *---------------------------------------------------------------------------*/

static void* safe_malloc(size_t size) {
    void *ptr = malloc(size);
    if (!ptr) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

static char* safe_strdup(const char *str) {
    if (!str) return NULL;
    char *dup = strdup(str);
    if (!dup) {
        fprintf(stderr, "String duplication failed\n");
        exit(1);
    }
    return dup;
}

/*---------------------------------------------------------------------------
 * String Utilities
 *---------------------------------------------------------------------------*/

static void trim_whitespace(char *str) {
    if (!str) return;
    
    char *start = str;
    while (isspace(*start)) start++;
    
    char *end = start + strlen(start) - 1;
    while (end > start && isspace(*end)) end--;
    
    if (start != str) {
        memmove(str, start, end - start + 1);
        str[end - start + 1] = '\0';
    } else {
        *(end + 1) = '\0';
    }
}

static char* strip_quotes(char *str) {
    if (!str) return NULL;
    
    char *start = str;
    if (*start == '"' || *start == '\'') start++;
    
    char *end = start + strlen(start) - 1;
    if (end > start && (*end == '"' || *end == '\'')) *end = '\0';
    
    return start;
}

static void parse_attribute_string(char *attr_str, Attribute **attrs) {
    char *p = attr_str;
    char *name_start = NULL;
    char *value_start = NULL;
    int in_name = 1;
    int in_quotes = 0;
    
    while (*p) {
        if (in_name) {
            if (isalpha(*p) || *p == '-') {
                name_start = p;
                while (isalpha(*p) || *p == '-' || isdigit(*p)) p++;
                in_name = 0;
                if (*p == '=') {
                    p++;
                    // Skip whitespace
                    while (isspace(*p)) p++;
                    if (*p == '"' || *p == '\'') {
                        char quote_char = *p;
                        p++;
                        value_start = p;
                        while (*p && *p != quote_char) p++;
                        if (*p == quote_char) {
                            *p = '\0';
                            p++;
                            
                            // Create attribute
                            Attribute *attr = safe_malloc(sizeof(Attribute));
                            attr->name = safe_strdup(name_start);
                            attr->value = safe_strdup(value_start);
                            attr->next = *attrs;
                            *attrs = attr;
                        }
                    }
                }
                in_name = 1;
            } else {
                p++;
            }
        }
    }
}

/*---------------------------------------------------------------------------
 * XML/HTML Parser
 *---------------------------------------------------------------------------*/

static Element* create_element(const char *tag) {
    Element *elem = safe_malloc(sizeof(Element));
    elem->tag = safe_strdup(tag);
    elem->attrs = NULL;
    elem->parent = NULL;
    elem->children = NULL;
    elem->next = NULL;
    elem->text_content = NULL;
    return elem;
}

static void free_element(Element *elem) {
    if (!elem) return;
    
    // Free attributes
    Attribute *attr = elem->attrs;
    while (attr) {
        Attribute *next = attr->next;
        free(attr->name);
        free(attr->value);
        free(attr);
        attr = next;
    }
    
    // Free children recursively
    Element *child = elem->children;
    while (child) {
        Element *next = child->next;
        free_element(child);
        child = next;
    }
    
    free(elem->tag);
    if (elem->text_content) free(elem->text_content);
    free(elem);
}

static char* get_attribute(Element *elem, const char *name) {
    Attribute *attr = elem->attrs;
    while (attr) {
        if (strcmp(attr->name, name) == 0) {
            return attr->value;
        }
        attr = attr->next;
    }
    return NULL;
}

static int get_int_attribute(Element *elem, const char *name, int default_value) {
    char *val = get_attribute(elem, name);
    if (val) return atoi(val);
    return default_value;
}

static double get_double_attribute(Element *elem, const char *name, double default_value) {
    char *val = get_attribute(elem, name);
    if (val) return atof(val);
    return default_value;
}

static gboolean get_bool_attribute(Element *elem, const char *name, gboolean default_value) {
    char *val = get_attribute(elem, name);
    if (!val) return default_value;
    
    if (strcmp(val, "true") == 0 || strcmp(val, "1") == 0 || strcmp(val, "yes") == 0) {
        return TRUE;
    }
    return FALSE;
}

static Element* parse_file(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        fprintf(stderr, "Cannot open file: %s\n", filename);
        return NULL;
    }
    
    // Read entire file
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    
    char *content = safe_malloc(size + 1);
    fread(content, 1, size, fp);
    content[size] = '\0';
    fclose(fp);
    
    Element *root = NULL;
    Element *current = NULL;
    char *p = content;
    
    while (*p) {
        // Skip whitespace
        while (isspace(*p)) p++;
        
        if (*p == '<') {
            p++;
            
            // Check if closing tag
            if (*p == '/') {
                p++;
                char *tag_start = p;
                while (*p && *p != '>') p++;
                if (*p == '>') {
                    int tag_len = p - tag_start;
                    char *tag = safe_malloc(tag_len + 1);
                    strncpy(tag, tag_start, tag_len);
                    tag[tag_len] = '\0';
                    
                    // Close current element
                    if (current && strcmp(current->tag, tag) == 0) {
                        current = current->parent;
                    }
                    free(tag);
                    p++;
                }
            } else {
                // Opening tag
                char *tag_start = p;
                while (*p && (isalnum(*p) || *p == '-')) p++;
                
                int tag_len = p - tag_start;
                char *tag = safe_malloc(tag_len + 1);
                strncpy(tag, tag_start, tag_len);
                tag[tag_len] = '\0';
                
                Element *elem = create_element(tag);
                free(tag);
                
                // Parse attributes
                while (*p && *p != '>' && *p != '/') {
                    if (isspace(*p)) {
                        p++;
                        continue;
                    }
                    
                    char *attr_name_start = p;
                    while (*p && (isalnum(*p) || *p == '-')) p++;
                    char *attr_name_end = p;
                    
                    // Skip whitespace
                    while (isspace(*p)) p++;
                    
                    if (*p == '=') {
                        p++;
                        while (isspace(*p)) p++;
                        
                        if (*p == '"' || *p == '\'') {
                            char quote = *p;
                            p++;
                            char *attr_val_start = p;
                            while (*p && *p != quote) p++;
                            char *attr_val_end = p;
                            if (*p == quote) p++;
                            
                            // Create attribute
                            Attribute *attr = safe_malloc(sizeof(Attribute));
                            int name_len = attr_name_end - attr_name_start;
                            attr->name = safe_malloc(name_len + 1);
                            strncpy(attr->name, attr_name_start, name_len);
                            attr->name[name_len] = '\0';
                            
                            int val_len = attr_val_end - attr_val_start;
                            attr->value = safe_malloc(val_len + 1);
                            strncpy(attr->value, attr_val_start, val_len);
                            attr->value[val_len] = '\0';
                            
                            attr->next = elem->attrs;
                            elem->attrs = attr;
                        }
                    }
                }
                
                // Check if self-closing
                int self_closing = 0;
                while (*p && *p != '>') {
                    if (*p == '/') self_closing = 1;
                    p++;
                }
                if (*p == '>') p++;
                
                // Add to tree
                if (!root) {
                    root = elem;
                    current = elem;
                } else if (current) {
                    // Add as child
                    elem->parent = current;
                    if (!current->children) {
                        current->children = elem;
                    } else {
                        Element *child = current->children;
                        while (child->next) child = child->next;
                        child->next = elem;
                    }
                    
                    if (!self_closing) {
                        current = elem;
                    }
                }
            }
        } else {
            // Text content
            char *text_start = p;
            while (*p && *p != '<') p++;
            
            if (p > text_start && current) {
                int text_len = p - text_start;
                char *text = safe_malloc(text_len + 1);
                strncpy(text, text_start, text_len);
                text[text_len] = '\0';
                trim_whitespace(text);
                
                if (strlen(text) > 0) {
                    if (current->text_content) {
                        char *new_text = safe_malloc(strlen(current->text_content) + strlen(text) + 2);
                        sprintf(new_text, "%s %s", current->text_content, text);
                        free(current->text_content);
                        current->text_content = new_text;
                        free(text);
                    } else {
                        current->text_content = text;
                    }
                } else {
                    free(text);
                }
            }
        }
    }
    
    free(content);
    return root;
}

/*---------------------------------------------------------------------------
 * Code Generation
 *---------------------------------------------------------------------------*/

static void generate_callback_declarations(FILE *out, Element *root) {
    fprintf(out, "// Callback function declarations\n");
    fprintf(out, "void on_button_click(GtkWidget *widget, gpointer data);\n");
    fprintf(out, "void on_toggle_toggled(GtkWidget *widget, gpointer data);\n");
    fprintf(out, "void on_check_toggled(GtkWidget *widget, gpointer data);\n");
    fprintf(out, "void on_radio_toggled(GtkWidget *widget, gpointer data);\n");
    fprintf(out, "void on_menu_activate(GtkWidget *widget, gpointer data);\n\n");
}

static void generate_callback_stubs(FILE *out, Element *root) {
    fprintf(out, "// Callback implementations\n");
    fprintf(out, "void on_button_click(GtkWidget *widget, gpointer data) {\n");
    fprintf(out, "    g_print(\"Button clicked: %%s\\n\", (char*)data);\n");
    fprintf(out, "}\n\n");
    
    fprintf(out, "void on_toggle_toggled(GtkWidget *widget, gpointer data) {\n");
    fprintf(out, "    gboolean active = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(widget));\n");
    fprintf(out, "    g_print(\"Toggle %%s: %%s\\n\", (char*)data, active ? \"ON\" : \"OFF\");\n");
    fprintf(out, "}\n\n");
    
    fprintf(out, "void on_check_toggled(GtkWidget *widget, gpointer data) {\n");
    fprintf(out, "    gboolean active = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(widget));\n");
    fprintf(out, "    g_print(\"Checkbox %%s: %%s\\n\", (char*)data, active ? \"checked\" : \"unchecked\");\n");
    fprintf(out, "}\n\n");
    
    fprintf(out, "void on_radio_toggled(GtkWidget *widget, gpointer data) {\n");
    fprintf(out, "    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(widget))) {\n");
    fprintf(out, "        g_print(\"Radio %%s selected\\n\", (char*)data);\n");
    fprintf(out, "    }\n");
    fprintf(out, "}\n\n");
    
    fprintf(out, "void on_menu_activate(GtkWidget *widget, gpointer data) {\n");
    fprintf(out, "    g_print(\"Menu item activated: %%s\\n\", (char*)data);\n");
    fprintf(out, "}\n\n");
}

static void generate_window_code(FILE *out, Element *window) {
    fprintf(out, "    // Create window\n");
    fprintf(out, "    window *wn = create_default_window();\n");
    
    char *title = get_attribute(window, "title");
    if (title) {
        fprintf(out, "    set_Window_Title(wn, \"%s\");\n", title);
    }
    
    int width = get_int_attribute(window, "width", 400);
    int height = get_int_attribute(window, "height", 300);
    fprintf(out, "    set_Window_Width(wn, %d);\n", width);
    fprintf(out, "    set_Window_Height(wn, %d);\n", height);
    
    char *bg_color = get_attribute(window, "bg-color");
    if (bg_color) {
        fprintf(out, "    set_Window_Background_Color(wn, \"%s\");\n", bg_color);
    }
    
    int resizable = get_bool_attribute(window, "resizable", TRUE);
    fprintf(out, "    set_Window_Resizable(wn, %s);\n", resizable ? "TRUE" : "FALSE");
    
    double opacity = get_double_attribute(window, "opacity", 1.0);
    if (opacity != 1.0) {
        fprintf(out, "    set_Window_Transparency(wn, %f);\n", opacity);
    }
    
    fprintf(out, "\n");
}

static void generate_label_code(FILE *out, Element *label, const char *var_name) {
    fprintf(out, "    label *%s = create_default_label();\n", var_name);
    
    char *text = get_attribute(label, "text");
    if (text) {
        fprintf(out, "    set_Label_Text(%s, \"%s\");\n", var_name, text);
    } else if (label->text_content) {
        fprintf(out, "    set_Label_Text(%s, \"%s\");\n", var_name, label->text_content);
    }
    
    int width = get_int_attribute(label, "width", -1);
    int height = get_int_attribute(label, "height", -1);
    if (width > 0 && height > 0) {
        fprintf(out, "    set_Label_Size(%s, %d, %d);\n", var_name, width, height);
    } else if (width > 0) {
        fprintf(out, "    set_Label_Size(%s, %d, -1);\n", var_name, width);
    } else if (height > 0) {
        fprintf(out, "    set_Label_Size(%s, -1, %d);\n", var_name, height);
    }
    
    char *color = get_attribute(label, "color");
    if (color) {
        fprintf(out, "    set_Label_Color(%s, \"%s\");\n", var_name, color);
    }
    
    char *style = get_attribute(label, "style");
    if (style) {
        fprintf(out, "    set_Label_Style(%s, \"%s\");\n", var_name, style);
    }
    
    char *font = get_attribute(label, "font");
    if (font) {
        fprintf(out, "    set_Label_Font_Family(%s, \"%s\");\n", var_name, font);
    }
    
    char *position = get_attribute(label, "position");
    if (position) {
        fprintf(out, "    set_Label_Position(%s, \"%s\");\n", var_name, position);
    }
}

static void generate_button_code(FILE *out, Element *button, const char *var_name) {
    fprintf(out, "    button *%s = create_default_button();\n", var_name);
    
    char *label = get_attribute(button, "label");
    if (label) {
        fprintf(out, "    set_Button_Label(%s, \"%s\");\n", var_name, label);
    } else if (button->text_content) {
        fprintf(out, "    set_Button_Label(%s, \"%s\");\n", var_name, button->text_content);
    }
    
    int width = get_int_attribute(button, "width", -1);
    int height = get_int_attribute(button, "height", -1);
    if (width > 0 && height > 0) {
        fprintf(out, "    set_Button_Size(%s, %d, %d);\n", var_name, width, height);
    }
    
    char *bg_color = get_attribute(button, "bg-color");
    if (bg_color) {
        fprintf(out, "    set_Button_Background_Color(%s, \"%s\");\n", var_name, bg_color);
    }
    
    char *bg_image = get_attribute(button, "bg-image");
    if (bg_image) {
        fprintf(out, "    set_Button_Background_Image(%s, \"%s\");\n", var_name, bg_image);
    }
    
    char *style = get_attribute(button, "style");
    if (style) {
        fprintf(out, "    set_Button_Label_Style(%s, \"%s\");\n", var_name, style);
    }
    
    char *signal = get_attribute(button, "signal");
    if (signal) {
        char *colon = strchr(signal, ':');
        if (colon) {
            *colon = '\0';
            char *signal_name = signal;
            char *callback = colon + 1;
            fprintf(out, "    set_Button_Signal_Data(%s, \"%s\", %s, \"%s\");\n", 
                    var_name, signal_name, callback, label ? label : "button");
        } else {
            fprintf(out, "    set_Button_Signal_Data(%s, \"clicked\", on_button_click, \"%s\");\n", 
                    var_name, label ? label : "button");
        }
    }
}

static void generate_check_button_code(FILE *out, Element *check, const char *var_name) {
    fprintf(out, "    check_button *%s = create_default_check_button();\n", var_name);
    
    char *label = get_attribute(check, "label");
    if (label) {
        fprintf(out, "    set_CheckButton_Text(%s, \"%s\");\n", var_name, label);
    }
    
    int active = get_bool_attribute(check, "active", FALSE);
    fprintf(out, "    set_CheckButton_Active(%s, %s);\n", var_name, active ? "TRUE" : "FALSE");
    
    char *signal = get_attribute(check, "signal");
    if (signal) {
        fprintf(out, "    set_CheckButton_Signal(%s, \"toggled\", on_check_toggled, \"%s\");\n", 
                var_name, label ? label : "checkbox");
    }
    
    char *bg_color = get_attribute(check, "bg-color");
    if (bg_color) {
        fprintf(out, "    set_CheckButton_Background_Color(%s, \"%s\");\n", var_name, bg_color);
    }
    
    char *color = get_attribute(check, "color");
    if (color) {
        fprintf(out, "    set_CheckButton_Color(%s, \"%s\");\n", var_name, color);
    }
}

static void generate_toggle_button_code(FILE *out, Element *toggle, const char *var_name) {
    fprintf(out, "    toggle_button *%s = create_default_toggle_button();\n", var_name);
    
    char *label = get_attribute(toggle, "label");
    if (label) {
        fprintf(out, "    set_ToggleButton_Text(%s, \"%s\");\n", var_name, label);
    }
    
    int active = get_bool_attribute(toggle, "active", FALSE);
    fprintf(out, "    set_ToggleButton_Active(%s, %s);\n", var_name, active ? "TRUE" : "FALSE");
    
    char *active_color = get_attribute(toggle, "active-color");
    if (active_color) {
        fprintf(out, "    set_ToggleButton_Active_Color(%s, \"%s\");\n", var_name, active_color);
    }
    
    char *inactive_color = get_attribute(toggle, "inactive-color");
    if (inactive_color) {
        fprintf(out, "    set_ToggleButton_Inactive_Color(%s, \"%s\");\n", var_name, inactive_color);
    }
    
    char *signal = get_attribute(toggle, "signal");
    if (signal) {
        fprintf(out, "    set_ToggleButton_Signal(%s, \"toggled\", on_toggle_toggled, \"%s\");\n", 
                var_name, label ? label : "toggle");
    }
}

static void generate_radio_button_code(FILE *out, Element *radio, const char *var_name, int *radio_count) {
    fprintf(out, "    radio_button *%s = create_default_radio_button();\n", var_name);
    
    char *label = get_attribute(radio, "label");
    if (label) {
        fprintf(out, "    set_RadioButton_Text(%s, \"%s\");\n", var_name, label);
    }
    
    int active = get_bool_attribute(radio, "active", FALSE);
    if (active && *radio_count == 0) {
        fprintf(out, "    set_RadioButton_Active(%s, TRUE);\n", var_name);
    }
    
    char *signal = get_attribute(radio, "signal");
    if (signal) {
        fprintf(out, "    set_RadioButton_Signal(%s, \"toggled\", on_radio_toggled, \"%s\");\n", 
                var_name, label ? label : "radio");
    }
    
    (*radio_count)++;
}

static void generate_progress_bar_code(FILE *out, Element *progress, const char *var_name) {
    fprintf(out, "    progress_bar *%s = create_default_progress();\n", var_name);
    
    double fraction = get_double_attribute(progress, "fraction", 0.0);
    if (fraction > 0) {
        fprintf(out, "    set_ProgressBar_Fraction(%s, %f);\n", var_name, fraction);
    }
    
    int width = get_int_attribute(progress, "width", -1);
    int height = get_int_attribute(progress, "height", -1);
    if (width > 0 && height > 0) {
        fprintf(out, "    set_ProgressBar_Size(%s, %d, %d);\n", var_name, width, height);
    }
    
    char *text = get_attribute(progress, "text");
    if (text) {
        fprintf(out, "    set_ProgressBar_Text(%s, \"%s\");\n", var_name, text);
    }
    
    int pulse = get_bool_attribute(progress, "pulse", FALSE);
    if (pulse) {
        fprintf(out, "    set_ProgressBar_Start_Pulsing(%s, 100);\n", var_name);
    }
    
    char *orientation = get_attribute(progress, "orientation");
    if (orientation && strcmp(orientation, "vertical") == 0) {
        fprintf(out, "    set_ProgressBar_Orientation(%s, GTK_ORIENTATION_VERTICAL);\n", var_name);
    }
}

static void generate_spinner_code(FILE *out, Element *spinner, const char *var_name) {
    fprintf(out, "    spinner *%s = create_default_spinner();\n", var_name);
    
    char *text = get_attribute(spinner, "text");
    if (text) {
        fprintf(out, "    set_Spinner_Text(%s, \"%s\");\n", var_name, text);
    }
    
    int active = get_bool_attribute(spinner, "active", TRUE);
    fprintf(out, "    set_Spinner_Active(%s, %s);\n", var_name, active ? "TRUE" : "FALSE");
    
    int width = get_int_attribute(spinner, "width", -1);
    int height = get_int_attribute(spinner, "height", -1);
    if (width > 0 && height > 0) {
        fprintf(out, "    set_Spinner_Size(%s, %d, %d);\n", var_name, width, height);
    }
}

static void generate_image_code(FILE *out, Element *image, const char *var_name) {
    fprintf(out, "    image *%s = create_default_image();\n", var_name);
    
    char *file = get_attribute(image, "file");
    if (file) {
        fprintf(out, "    set_Image_File_Name(%s, \"%s\");\n", var_name, file);
    }
    
    char *icon = get_attribute(image, "icon");
    if (icon) {
        fprintf(out, "    // set_Image_Icon_Name(%s, \"%s\"); // Requires function addition\n", var_name, icon);
    }
    
    int width = get_int_attribute(image, "width", -1);
    int height = get_int_attribute(image, "height", -1);
    if (width > 0 && height > 0) {
        fprintf(out, "    set_Image_Size(%s, %d, %d);\n", var_name, width, height);
    }
    
    int radius = get_int_attribute(image, "radius", 0);
    if (radius > 0) {
        fprintf(out, "    set_Image_Border_Radius(%s, %d);\n", var_name, radius);
    }
    
    char *position = get_attribute(image, "position");
    if (position) {
        fprintf(out, "    set_Image_Position(%s, \"%s\");\n", var_name, position);
    }
}

static void generate_link_button_code(FILE *out, Element *link, const char *var_name) {
    fprintf(out, "    link_button *%s = create_default_link_button();\n", var_name);
    
    char *label = get_attribute(link, "label");
    if (label) {
        fprintf(out, "    set_LinkButton_Text(%s, \"%s\");\n", var_name, label);
    }
    
    char *url = get_attribute(link, "url");
    if (url) {
        fprintf(out, "    set_LinkButton_Url(%s, \"%s\");\n", var_name, url);
    }
    
    char *color = get_attribute(link, "color");
    if (color) {
        fprintf(out, "    set_LinkButton_Color(%s, \"%s\");\n", var_name, color);
    }
}

static void generate_menu_bar_code(FILE *out, Element *menubar, const char *var_name) {
    fprintf(out, "    tradmenu *%s = tradmenu_new();\n", var_name);
    
    char *bg_color = get_attribute(menubar, "bg-color");
    char *text_color = get_attribute(menubar, "text-color");
    char *font = get_attribute(menubar, "font");
    
    if (bg_color || text_color || font) {
        fprintf(out, "    tradmenu_set_style(%s, %s, %s, %s);\n", var_name,
                bg_color ? g_strdup_printf("\"%s\"", bg_color) : "NULL",
                text_color ? g_strdup_printf("\"%s\"", text_color) : "NULL",
                font ? g_strdup_printf("\"%s\"", font) : "NULL");
    }
    
    // Process menu items
    Element *child = menubar->children;
    while (child) {
        if (strcmp(child->tag, "menu") == 0) {
            char *menu_name = get_attribute(child, "name");
            if (menu_name) {
                Element *item = child->children;
                while (item) {
                    if (strcmp(item->tag, "item") == 0) {
                        char *label = get_attribute(item, "label");
                        char *icon = get_attribute(item, "icon");
                        if (label) {
                            if (icon) {
                                fprintf(out, "    tradmenu_add_item_icon(%s, \"%s\", \"%s\", \"%s\", on_menu_activate);\n",
                                        var_name, menu_name, label, icon);
                            } else {
                                fprintf(out, "    tradmenu_add_item(%s, \"%s\", \"%s\", on_menu_activate);\n",
                                        var_name, menu_name, label);
                            }
                        }
                    } else if (strcmp(item->tag, "separator") == 0) {
                        fprintf(out, "    tradmenu_add_sep(%s, \"%s\");\n", var_name, menu_name);
                    } else if (strcmp(item->tag, "check") == 0) {
                        char *label = get_attribute(item, "label");
                        int active = get_bool_attribute(item, "active", 0);
                        if (label) {
                            fprintf(out, "    tradmenu_add_check(%s, \"%s\", \"%s\", %d, on_menu_activate);\n",
                                    var_name, menu_name, label, active);
                        }
                    }
                    item = item->next;
                }
            }
        }
        child = child->next;
    }
}

static void generate_box_code(FILE *out, Element *box, const char *var_name, int *box_counter) {
    if (strcmp(box->tag, "vbox") == 0) {
        int spacing = get_int_attribute(box, "spacing", 0);
        int homogeneous = get_bool_attribute(box, "homogeneous", FALSE);
        fprintf(out, "    box *%s = create_vbox(%d, %s);\n", var_name, spacing, homogeneous ? "TRUE" : "FALSE");
    } else {
        int spacing = get_int_attribute(box, "spacing", 0);
        int homogeneous = get_bool_attribute(box, "homogeneous", FALSE);
        fprintf(out, "    box *%s = create_hbox(%d, %s);\n", var_name, spacing, homogeneous ? "TRUE" : "FALSE");
    }
    
    int margin = get_int_attribute(box, "margin", 0);
    if (margin > 0) {
        fprintf(out, "    set_Box_Margin_All(%s, %d);\n", var_name, margin);
    }
    
    char *bg_color = get_attribute(box, "bg-color");
    if (bg_color) {
        fprintf(out, "    set_Box_Background_Color(%s, \"%s\");\n", var_name, bg_color);
    }
    
    int expand = get_bool_attribute(box, "expand", FALSE);
    int fill = get_bool_attribute(box, "fill", TRUE);
    int padding = get_int_attribute(box, "padding", 0);
    if (expand || !fill || padding > 0) {
        fprintf(out, "    set_Box_Expand(%s, %s);\n", var_name, expand ? "TRUE" : "FALSE");
        fprintf(out, "    set_Box_Fill(%s, %s);\n", var_name, fill ? "TRUE" : "FALSE");
        fprintf(out, "    set_Box_Padding(%s, %d);\n", var_name, padding);
    }
}

static void generate_widget_code(FILE *out, Element *elem, const char *parent_box, int *widget_counter, int *radio_counter) {
    char var_name[64];
    sprintf(var_name, "widget_%d", (*widget_counter)++);
    
    if (strcmp(elem->tag, "label") == 0) {
        generate_label_code(out, elem, var_name);
        fprintf(out, "    add_Label_To_Box(%s, %s);\n", parent_box, var_name);
    } 
    else if (strcmp(elem->tag, "button") == 0) {
        generate_button_code(out, elem, var_name);
        fprintf(out, "    add_Button_To_Box(%s, %s);\n", parent_box, var_name);
    }
    else if (strcmp(elem->tag, "check") == 0) {
        generate_check_button_code(out, elem, var_name);
        fprintf(out, "    add_CheckButton_To_Box(%s, %s);\n", parent_box, var_name);
    }
    else if (strcmp(elem->tag, "toggle") == 0) {
        generate_toggle_button_code(out, elem, var_name);
        fprintf(out, "    add_ToggleButton_To_Box(%s, %s);\n", parent_box, var_name);
    }
    else if (strcmp(elem->tag, "radio") == 0) {
        generate_radio_button_code(out, elem, var_name, radio_counter);
        fprintf(out, "    add_RadioButton_To_Box(%s, %s);\n", parent_box, var_name);
    }
    else if (strcmp(elem->tag, "progress") == 0) {
        generate_progress_bar_code(out, elem, var_name);
        fprintf(out, "    add_ProgressBar_To_Box(%s, %s);\n", parent_box, var_name);
    }
    else if (strcmp(elem->tag, "spinner") == 0) {
        generate_spinner_code(out, elem, var_name);
        fprintf(out, "    add_Spinner_To_Box(%s, %s);\n", parent_box, var_name);
    }
    else if (strcmp(elem->tag, "image") == 0) {
        generate_image_code(out, elem, var_name);
        fprintf(out, "    add_Image_To_Box(%s, %s);\n", parent_box, var_name);
    }
    else if (strcmp(elem->tag, "link") == 0) {
        generate_link_button_code(out, elem, var_name);
        fprintf(out, "    add_LinkButton_To_Box(%s, %s);\n", parent_box, var_name);
    }
    else if (strcmp(elem->tag, "vbox") == 0 || strcmp(elem->tag, "hbox") == 0) {
        char box_name[64];
        sprintf(box_name, "box_%d", (*widget_counter)++);
        generate_box_code(out, elem, box_name, widget_counter);
        fprintf(out, "    add_Box_To_Box(%s, %s);\n", parent_box, box_name);
        
        // Process children of this box
        Element *child = elem->children;
        while (child) {
            generate_widget_code(out, child, box_name, widget_counter, radio_counter);
            child = child->next;
        }
    }
    else if (strcmp(elem->tag, "menubar") == 0) {
        char menu_name[64];
        sprintf(menu_name, "menu_%d", (*widget_counter)++);
        generate_menu_bar_code(out, elem, menu_name);
        fprintf(out, "    add_Tradmenu_To_Box(%s, %s);\n", parent_box, menu_name);
    }
}

static void generate_main_function(FILE *out, Element *root) {
    fprintf(out, "int main(int argc, char *argv[]) {\n");
    fprintf(out, "    ProgramStart();\n\n");
    
    // Find window element
    Element *window = root;
    while (window && strcmp(window->tag, "window") != 0) {
        window = window->children;
    }
    
    if (!window) {
        fprintf(stderr, "No window element found\n");
        return;
    }
    
    generate_window_code(out, window);
    
    // Create main container
    fprintf(out, "    // Create main container\n");
    fprintf(out, "    box *main_box = create_vbox(0, FALSE);\n\n");
    
    int widget_counter = 0;
    int radio_counter = 0;
    
    // Process window children
    Element *child = window->children;
    while (child) {
        if (strcmp(child->tag, "vbox") == 0 || strcmp(child->tag, "hbox") == 0) {
            char box_name[64];
            sprintf(box_name, "main_content");
            generate_box_code(out, child, box_name, &widget_counter);
            fprintf(out, "    add_Box_To_Box(main_box, %s);\n", box_name);
            
            // Process children of this box
            Element *subchild = child->children;
            while (subchild) {
                generate_widget_code(out, subchild, box_name, &widget_counter, &radio_counter);
                subchild = subchild->next;
            }
        } else {
            generate_widget_code(out, child, "main_box", &widget_counter, &radio_counter);
        }
        child = child->next;
    }
    
    fprintf(out, "\n    // Add main box to window\n");
    fprintf(out, "    add_Box_To_Window(wn, main_box);\n\n");
    
    fprintf(out, "    // Display window and start main loop\n");
    fprintf(out, "    DisplayWindow(wn);\n");
    fprintf(out, "    Closing_Window(wn);\n");
    fprintf(out, "    MainStart();\n\n");
    
    fprintf(out, "    // Cleanup\n");
    fprintf(out, "    free_box(main_box);\n");
    fprintf(out, "    return 0;\n");
    fprintf(out, "}\n");
}

/*---------------------------------------------------------------------------
 * Main Parser Function
 *---------------------------------------------------------------------------*/

void parse_and_generate(const char *input_file, const char *output_file) {
    printf("Parsing %s...\n", input_file);
    
    Element *root = parse_file(input_file);
    if (!root) {
        fprintf(stderr, "Failed to parse input file\n");
        return;
    }
    
    FILE *out = fopen(output_file, "w");
    if (!out) {
        fprintf(stderr, "Cannot create output file: %s\n", output_file);
        free_element(root);
        return;
    }
    
    // Generate header
    fprintf(out, "// Generated GTK3 Application\n");
    fprintf(out, "// Source: %s\n", input_file);
    fprintf(out, "// Generated by GTK3 Parser\n\n");
    
    fprintf(out, "#include \"structures.h\"\n");
    fprintf(out, "#include <stdio.h>\n\n");
    
    generate_callback_declarations(out, root);
    generate_callback_stubs(out, root);
    
    generate_main_function(out, root);
    
    fclose(out);
    free_element(root);
    
    printf("Generated %s successfully\n", output_file);
}

/*---------------------------------------------------------------------------
 * Main Entry Point
 *---------------------------------------------------------------------------*/

int main(int argc, char *argv[]) {
    const char *input_file = NULL;
    const char *output_file = NULL;
    
    if (argc < 2) {
        printf("Usage: %s <input.ui> [output.c]\n", argv[0]);
        printf("\nExample input.ui:\n");
        printf("<window title=\"My App\" width=\"400\" height=\"300\">\n");
        printf("    <vbox spacing=\"10\" margin=\"20\">\n");
        printf("        <label text=\"Welcome\" color=\"#3498db\" style=\"bold\"/>\n");
        printf("        <button label=\"Click Me\" bg-color=\"#e74c3c\" signal=\"clicked:on_button_click\"/>\n");
        printf("    </vbox>\n");
        printf("</window>\n");
        return 1;
    }
    
    input_file = argv[1];
    
    if (argc >= 3) {
        output_file = argv[2];
    } else {
        // Generate output filename from input
        char *out_name = malloc(strlen(input_file) + 3);
        strcpy(out_name, input_file);
        char *dot = strrchr(out_name, '.');
        if (dot) *dot = '\0';
        strcat(out_name, ".c");
        output_file = out_name;
    }
    
    parse_and_generate(input_file, output_file);
    
    return 0;
}