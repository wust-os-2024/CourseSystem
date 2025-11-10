#include "menu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// #ifdef _WIN32
// #include <windows.h>
// #else
// #include <unistd.h>
// #endif

void clear_screen(void) {
// #ifdef _WIN32
//     system("cls");
// #else
//     system("clear");
// #endif
    system("clear");
}

void show_main_menu(void) {
    printf("\n****************************************************\n");
    printf("*           欢迎使用wust选课管理系统V1.0           *\n");
    printf("****************************************************\n");
    printf("*           🙏 1. 学生系统                        *\n");
    printf("*           🙏 2. 教师系统                        *\n");
    printf("*           🙏 0. 退出系统                        *\n");
    printf("****************************************************\n");
    printf("请选择: ");
}

void show_student_menu(void) {
    printf("\n============ 学生选课系统 ============\n");
    printf("1. 选课\n");
    printf("2. 退课\n");
    printf("3. 查看已选课程\n");
    printf("0. 返回主菜单\n");
    printf("======================================\n");
    printf("请选择: ");
}

void show_teacher_menu(void) {
    printf("\n============ 教师管理系统 ============\n");
    printf("1. 添加课程\n");
    printf("2. 删除课程\n");
    printf("3. 开放选课\n");
    printf("4. 关闭选课\n");
    printf("5. 查看课程信息\n");
    printf("0. 返回主菜单\n");
    printf("======================================\n");
    printf("请选择: ");
}

void handle_student_menu(Storage *s) {
    char id[MAX_ID_LEN];
    char course_id[MAX_ID_LEN];
    char choice;
    
    printf("\n请输入学号: ");
    scanf("%19s", id);
    
    Student *stu = storage_find_student(s, id);
    if (!stu) {
        printf("未找到该学生！\n");
        return;
    }
    clear_screen();
    show_student_menu();
    scanf(" %c", &choice);
    while (choice != '0') {
        
        switch (choice) {
            case '1': // 选课
                printf("请输入课程号: ");
                scanf("%19s", course_id);
                if (student_add_course(s,stu, course_id)) {
                    printf("选课失败！\n");
                } else {
                    printf("选课成功！\n");
                }
                break;
                
            case '2': // 退课
                printf("请输入课程号: ");
                scanf("%19s", course_id);
                if (student_drop_course(s,stu, course_id)) {
                    printf("退课失败！\n");
                } else {
                    printf("退课成功！\n");
                }
                break;
                
            case '3': // 查看课程
                student_print_info(stu);
                break;
                
            case '0': // 返回
                break;
                
            default:
                printf("无效选择！\n");
        }
        
        if (choice != '0') {
            printf("\n按回车键继续...");
            while (getchar() != '\n'); // 清除输入缓冲区
            while (getchar() != '\n'); // 等待用户按回车
        }
        clear_screen();
        show_student_menu();
        scanf(" %c", &choice);
    } ;
}

void handle_teacher_menu(Storage *s) {
    char id[MAX_ID_LEN];
    char course_id[MAX_ID_LEN];
    char course_name[50];
    char choice;
    
    printf("\n请输入职工号: ");
    scanf("%19s", id);
    
    Teacher *teacher = storage_find_teacher(s, id);
    if (!teacher) {
        printf("未找到该教师！\n");
        return;
    }
    
    do {
        clear_screen();
        show_teacher_menu();
        scanf(" %c", &choice);
        
        switch (choice) {
            case '1': // 添加课程
                printf("请输入课程号: ");
                scanf("%19s", course_id);
                printf("请输入课程名: ");
                scanf("%49s", course_name);
                
                // 创建新课程
                if (s->course_count >= MAX_COURSES) {
                    printf("课程数量已达上限！\n");
                    break;
                }
                
                Course *new_course = &s->courses[s->course_count];
                course_init(new_course, course_name, course_id, id);
                s->course_count++;
                
                // 添加到教师课程列表
                if (teacher_add_course(teacher, course_id)) {
                    printf("添加课程失败！\n");
                } else {
                    printf("添加课程成功！\n");
                }
                break;
                
            case '2': // 删除课程
                printf("请输入课程号: ");
                scanf("%19s", course_id);
                
                // 从全局课程列表中移除
                int remove_result = storage_remove_course(s, course_id);
                
                if (remove_result == -1) {
                    printf("无效参数！\n");
                } else if (remove_result == -2) {
                    printf("课程不存在！\n");
                } else if (remove_result == -3) {
                    printf("删除失败：有学生已选该课程！\n");
                } else {
                    // 从教师课程列表中移除
                    if (teacher_remove_course(teacher, course_id)) {
                        printf("警告：课程删了，但是教师列表没删\n");
                    } else {
                        printf("删除课程成功！\n");
                    }
                }
                break;
                
            case '3': // 开放选课
                printf("请输入课程号: ");
                scanf("%19s", course_id);
                Course *course = storage_find_course(s, course_id);
                if (course && strcmp(course->teacher_id, id) == 0) {
                    course_open(course);
                    printf("课程已开放选课！\n");
                } else {
                    printf("课程不存在或您不是授课教师！\n");
                }
                break;
                
            case '4': // 关闭选课
                printf("请输入课程号: ");
                scanf("%19s", course_id);
                course = storage_find_course(s, course_id);
                if (course && strcmp(course->teacher_id, id) == 0) {
                    course_close(course);
                    printf("课程已关闭选课！\n");
                } else {
                    printf("课程不存在或您不是授课教师！\n");
                }
                break;
                
            case '5': // 查看课程信息
                printf("请输入课程号: ");
                scanf("%19s", course_id);
                course = storage_find_course(s, course_id);
                if (course && strcmp(course->teacher_id, id) == 0) {
                    course_print_info(course);
                } else {
                    printf("课程不存在或您不是授课教师！\n");
                }
                break;
                
            case '0': // 返回
                break;
                
            default:
                printf("无效选择！\n");
        }
        
        if (choice != '0') {
            printf("\n按回车键继续...");
            while (getchar() != '\n'); // 清除输入缓冲区
            while (getchar() != '\n'); // 等待用户按回车
        }
    } while (choice != '0');
}