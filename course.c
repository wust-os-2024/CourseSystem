#include "course.h"
#include <stdio.h>
#include <string.h>

void course_init(Course *c, const char *name, const char *id, const char *teacher_id) {
    if (!c || !name || !id || !teacher_id) return;
    
    // strncpy(c->name, name, MAX_NAME_LEN - 1);
    // c->name[MAX_NAME_LEN - 1] = '\0';
    strcpy(c->name, name);
    
    // strncpy(c->id, id, MAX_ID_LEN - 1);
    // c->id[MAX_ID_LEN - 1] = '\0';
    strcpy(c->id, id);
    
    // strncpy(c->teacher_id, teacher_id, MAX_ID_LEN - 1);
    // c->teacher_id[MAX_ID_LEN - 1] = '\0';
    strcpy(c->teacher_id, teacher_id);

    c->enrollment_count = 0;
    
    c->is_open = 0;
}

void course_open(Course *c) {
    if (c) c->is_open = 1;
}

void course_close(Course *c) {
    if (c) c->is_open = 0;
}

int course_is_open(const Course *c) {
    return c ? c->is_open : 0;
}

void course_print_info(const Course *c) {
    if (!c) return;
    
    printf("\n课程信息\n");
    printf("--------------------------------\n");
    printf("课程名: %s\n", c->name);
    printf("课程号: %s\n", c->id);
    printf("授课教师: %s\n", c->teacher_id);
    printf("选课状态: %s\n", c->is_open ? "开放" : "关闭");
    printf("--------------------------------\n");

    printf("\n课程信息\n");
    printf("--------------------------------\n");
    printf("课程名: %s\n", c->name);
    printf("课程号: %s\n", c->id);
    printf("授课教师: %s\n", c->teacher_id);
    printf("选课状态: %s\n", c->is_open ? "开放" : "关闭");
    printf("选课人数: %d/%d\n", c->enrollment_count, MAX_ENROLLMENT);
    printf("--------------------------------\n");
}