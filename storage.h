#ifndef STORAGE_H
#define STORAGE_H

#include "student.h"
#include "teacher.h"
#include "course.h"

#define MAX_STUDENTS 100  //最大学生数量
#define MAX_TEACHERS 50   //最大老师数量
#define MAX_COURSES 200   //最大系统课程数量

typedef struct Storage{
    Student students[MAX_STUDENTS];
    Teacher teachers[MAX_TEACHERS];
    Course courses[MAX_COURSES];
    int student_count;
    int teacher_count;
    int course_count;
} Storage;



void storage_init(Storage *s);
int storage_save_to_file(Storage *s, const char *filename);
int storage_load_from_file(Storage *s, const char *filename);
Student* storage_find_student(Storage *s, const char *id);
Teacher* storage_find_teacher(Storage *s, const char *id);
Course* storage_find_course(Storage *s, const char *id);
int storage_remove_course(Storage *s, const char *course_id);

#endif