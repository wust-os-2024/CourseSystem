#ifndef COURSE_H
#define COURSE_H

#define MAX_NAME_LEN 50   //课程的名字最大长度
#define MAX_ID_LEN 20     //课程编号，职工号
#define MAX_ENROLLMENT 50 //课程最多被几个学生选

typedef struct {
    char name[MAX_NAME_LEN];     
    char id[MAX_ID_LEN];
    char teacher_id[MAX_ID_LEN];
    int is_open;
    int enrollment_count;  //加一个功能真的钥匙了
} Course;



void course_init(Course *c, const char *name, const char *id, const char *teacher_id);
void course_open(Course *c);
void course_close(Course *c);
int course_is_open(const Course *c);
void course_print_info(const Course *c);

#endif