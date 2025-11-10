#include "storage.h"
#include "menu.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    Storage sys_data;
    storage_init(&sys_data);
    
    // 尝试加载数据,不等于0说明读取不成功
    if (storage_load_from_file(&sys_data, "system.dat") != 0) {
        
        student_init(&sys_data.students[0], "张三", "2024001");//姓名+学号
        student_init(&sys_data.students[1], "李四", "2024002");
        sys_data.student_count = 2;
        
        teacher_init(&sys_data.teachers[0], "王教授", "T001");//姓名+职工号
        teacher_init(&sys_data.teachers[1], "李教授", "T002");
        sys_data.teacher_count = 2;
        
        course_init(&sys_data.courses[0], "C语言程序设计", "C001", "T001");//名称+课程号+授课老师职工号
        course_init(&sys_data.courses[1], "数据结构", "C002", "T002");
        sys_data.course_count = 2;
    }
    
    char choice;
    do {
        clear_screen();
        show_main_menu();
        scanf(" %c", &choice);
        
        // 清除输入缓冲区
        while (getchar() != '\n');
        
        switch (choice) {
            case '1': // 学生系统
                handle_student_menu(&sys_data);
                break;
                
            case '2': // 教师系统
                handle_teacher_menu(&sys_data);
                break;
                
            case '0': // 退出
                if (storage_save_to_file(&sys_data, "system.dat") == 0) {
                    printf("系统数据已保存！\n");
                } else {
                    printf("数据保存失败！\n");
                }
                printf("拜拜了您勒！\n");
                break;
                
            default:
                printf("无效选择，请重新输入！\n");
                printf("\n按回车键继续...");
                while (getchar() != '\n');
        }
    } while (choice != '0');
    
    return 0;
}