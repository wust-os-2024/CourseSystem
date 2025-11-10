#include "student.h"
#include "storage.h"

#include <stdio.h>
#include <string.h>

void student_init(Student *s,char *name,char *id) {
    if (!s || !name || !id) return;
    
    // strncpy(s->name, name, MAX_NAME_LEN - 1);
    // s->name[MAX_NAME_LEN - 1] = '\0';
    strcpy(s->name,name);
    
    // strncpy(s->id, id, MAX_ID_LEN - 1);
    // s->id[MAX_ID_LEN - 1] = '\0';
    strcpy(s->id,id);
    
    s->course_count = 0;
}

int student_add_course(Storage *storage,Student *s,char *course_id) {
    if (!s || !course_id) return -1;
    
    if (s->course_count >= MAX_COURSES_PER_STUDENT) {
        fprintf(stderr, "选课失败：这么多课上得过来吗你\n");
        return -2;
    }
    
    for (int i = 0; i < s->course_count; i++) {
        if (strcmp(s->courses[i], course_id) == 0) {
            fprintf(stderr, "选课失败：已选该课程\n");
            return -3;
        }
    }

    Course *course = storage_find_course(storage, course_id);
    if (!course) {
        fprintf(stderr, "选课失败：课程不存在\n");
        return -4;
    }
    
    // 检查课程是否开放
    if (!course->is_open) {
        fprintf(stderr, "选课失败：课程未开放选课\n");
        return -5;
    }

    if (course->enrollment_count) {
        fprintf(stderr, "选课失败：课程已满（%d/%d)\n", 
                course->enrollment_count, MAX_ENROLLMENT);
        return -6;
    }
    
    // strncpy(s->courses[s->course_count], course_id, MAX_ID_LEN - 1);
    // s->courses[s->course_count][MAX_ID_LEN - 1] = '\0';
    strcpy(s->courses[s->course_count], course_id);
    s->course_count++;
    course->enrollment_count++;
    
    return 0;
}

int student_drop_course(Storage *storage,Student *s,char *course_id) {
    if (!s || !course_id) return -1;
    
    int found = 0;
    for (int i = 0; i < s->course_count; i++) {
        if (strcmp(s->courses[i], course_id) == 0) {
            found = 1;
            for (int j = i; j < s->course_count - 1; j++) {
                strcpy(s->courses[j], s->courses[j+1]);
            }
            s->course_count--;
            break;
        }
    }
    
    if (!found) {
        fprintf(stderr, "退课失败：未找到该课程\n");
        return -2;
    }

    Course *course = storage_find_course(storage, course_id);
    if (course && found) {
        course->enrollment_count--;
        // if (course->enrollment_count < 0) {
        //     course->enrollment_count = 0;  // 防止负数
        // }
    }
    
    return 0;
}

void student_print_info(const Student *s) {
    if (!s) return;
    
    printf("\n学生信息\n");
    printf("--------------------------------\n");
    printf("姓名: %s\n", s->name);
    printf("学号: %s\n", s->id);
    printf("已选课程 (%d门):\n", s->course_count);
    
    for (int i = 0; i < s->course_count; i++) {
        printf("  - %s\n", s->courses[i]);
    }
    printf("--------------------------------\n");
}