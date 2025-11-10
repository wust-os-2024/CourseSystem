#include "teacher.h"
#include <stdio.h>
#include <string.h>

void teacher_init(Teacher *t, const char *name, const char *id) {
    if (!t || !name || !id) return;
    
    strncpy(t->name, name, MAX_NAME_LEN - 1);
    t->name[MAX_NAME_LEN - 1] = '\0';
    
    strncpy(t->id, id, MAX_ID_LEN - 1);
    t->id[MAX_ID_LEN - 1] = '\0';
    
    t->course_count = 0;
}

int teacher_add_course(Teacher *t, const char *course_id) {
    if (!t || !course_id) return -1;
    
    if (t->course_count >= MAX_COURSES_PER_TEACHER) {
        fprintf(stderr, "添加失败：这么多课教的过来吗您\n");
        return -2;
    }
    
    for (int i = 0; i < t->course_count; i++) {
        if (strcmp(t->courses[i], course_id) == 0) {
            fprintf(stderr, "添加失败：已开设该课程\n");
            return -3;
        }
    }
    
    // strncpy(t->courses[t->course_count], course_id, MAX_ID_LEN - 1);
    // t->courses[t->course_count][MAX_ID_LEN - 1] = '\0';
    strcpy(t->courses[t->course_count], course_id);
    t->course_count++;
    
    return 0;
}

int teacher_remove_course(Teacher *t, const char *course_id) {
    if (!t || !course_id) return -1;
    
    int found = 0;
    for (int i = 0; i < t->course_count; i++) {
        if (strcmp(t->courses[i], course_id) == 0) {
            found = 1;
            for (int j = i; j < t->course_count - 1; j++) {
                strcpy(t->courses[j], t->courses[j+1]);
            }
            t->course_count--;
            break;
        }
    }
    
    if (!found) {
        fprintf(stderr, "移除失败：未找到该课程\n");
        return -2;
    }
    
    return 0;
}

void teacher_print_info(const Teacher *t) {
    if (!t) return;
    
    printf("\n教师信息\n");
    printf("--------------------------------\n");
    printf("姓名: %s\n", t->name);
    printf("职工号: %s\n", t->id);
    printf("开设课程 (%d门):\n", t->course_count);
    
    for (int i = 0; i < t->course_count; i++) {
        printf("  - %s\n", t->courses[i]);
    }
    printf("--------------------------------\n");
}