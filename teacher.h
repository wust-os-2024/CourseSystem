#ifndef TEACHER_H
#define TEACHER_H

#define MAX_NAME_LEN 50               //姓名
#define MAX_ID_LEN 20                 //职工号，课程编号
#define MAX_COURSES_PER_TEACHER 10    //老师最多可教课程的数量

typedef struct {
    char name[MAX_NAME_LEN];
    char id[MAX_ID_LEN];
    char courses[MAX_COURSES_PER_TEACHER][MAX_ID_LEN];
    int course_count;
} Teacher;

void teacher_init(Teacher *t, const char *name, const char *id);
int teacher_add_course(Teacher *t, const char *course_id);
int teacher_remove_course(Teacher *t, const char *course_id);
void teacher_print_info(const Teacher *t);

#endif