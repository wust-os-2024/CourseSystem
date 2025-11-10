// view_data.c
#include <stdio.h>
#include <stdlib.h>
#include "storage.h"

int main() {
    Storage sys_data;
    storage_init(&sys_data);
    
    if (storage_load_from_file(&sys_data, "system.dat") != 0) {
        printf("加载数据失败！\n");
        return 1;
    }
    
    // 打印所有学生
    printf("===== 学生信息 =====\n");
    for (int i = 0; i < sys_data.student_count; i++) {
        printf("学生 %d: %s (%s)\n", i+1, 
               sys_data.students[i].name, 
               sys_data.students[i].id);
    }
    
    // 打印所有教师
    printf("\n===== 教师信息 =====\n");
    for (int i = 0; i < sys_data.teacher_count; i++) {
        printf("教师 %d: %s (%s)\n", i+1, 
               sys_data.teachers[i].name, 
               sys_data.teachers[i].id);
    }
    
    // 打印所有课程
    printf("\n===== 课程信息 =====\n");
    for (int i = 0; i < sys_data.course_count; i++) {
        printf("课程 %d: %s (%s), 教师: %s\n", i+1, 
               sys_data.courses[i].name, 
               sys_data.courses[i].id,
               sys_data.courses[i].teacher_id);
    }
    
    return 0;
}