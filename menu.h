#ifndef MENU_H
#define MENU_H

#include "storage.h"

void clear_screen(void);
void show_main_menu(void);
void show_student_menu(void);
void show_teacher_menu(void);
void handle_student_menu(Storage *s);
void handle_teacher_menu(Storage *s);

#endif