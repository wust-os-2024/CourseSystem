#ifndef STUDENT_H
#define STUDENT_H

typedef struct Storage Storage;


#define MAX_NAME_LEN 50               //名字
#define MAX_ID_LEN 20                 //学号，课程编号
#define MAX_COURSES_PER_STUDENT 10    //学生最多可选择的课程


typedef struct {
    char name[MAX_NAME_LEN];
    char id[MAX_ID_LEN];
    char courses[MAX_COURSES_PER_STUDENT][MAX_ID_LEN];
    int course_count;
} Student;




void student_init(Student *s,char *name, char *id);
int student_add_course(Storage *storage,Student *s,char *course_id);
int student_drop_course(Storage *storage,Student *s,char *course_id);
void student_print_info(const Student *s);

#endif