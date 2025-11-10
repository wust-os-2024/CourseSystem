#include "storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void storage_init(Storage *s) {
    if (!s) return;
    memset(s, 0, sizeof(Storage));
}

int storage_save_to_file(Storage *s, const char *filename) {
    if (!s || !filename) return -1;
    
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("保存文件失败");
        return -2;
    }
    
    // 写入存储结构
    if (fwrite(s, sizeof(Storage), 1, fp) != 1) {
        fclose(fp);
        return -3;
    }
    
    fclose(fp);
    return 0;
}

int storage_load_from_file(Storage *s, const char *filename) {
    if (!s || !filename) return -1;
    
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("加载文件失败");
        return -2;
    }
    
    // 读取存储结构
    if (fread(s, sizeof(Storage), 1, fp) != 1) {
        fclose(fp);
        return -3;
    }
    
    fclose(fp);
    return 0;
}

Student* storage_find_student(Storage *s, const char *id) {
    if (!s || !id) return NULL;
    
    for (int i = 0; i < s->student_count; i++) {
        if (strcmp(s->students[i].id, id) == 0) {
            return &s->students[i];
        }
    }
    return NULL;
}

Teacher* storage_find_teacher(Storage *s, const char *id) {
    if (!s || !id) return NULL;
    
    for (int i = 0; i < s->teacher_count; i++) {
        if (strcmp(s->teachers[i].id, id) == 0) {
            return &s->teachers[i];
        }
    }
    return NULL;
}

Course* storage_find_course(Storage *s, const char *id) {
    if (!s || !id) return NULL;
    
    for (int i = 0; i < s->course_count; i++) {
        if (strcmp(s->courses[i].id, id) == 0) {
            return &s->courses[i];
        }
    }
    return NULL;
}

int storage_remove_course(Storage *s, const char *course_id) {
    if (!s || !course_id) return -1;
    

    
    int found_index = -1;
    // 查找课程索引
    for (int i = 0; i < s->course_count; i++) {
        if (strcmp(s->courses[i].id, course_id) == 0) {
            found_index = i;
            break;
        }
    }
    
    if (found_index == -1) {
        fprintf(stderr,"未找到课程\n");
        return -2;
    }
    
    // 这样检查是否有学生选了该课程好慢呀，可以给课程设计一个属性，来判断是非有学生选，正好课程不是一般都有最大人数码
    // for (int i = 0; i < s->student_count; i++) {
    //     for (int j = 0; j < s->students[i].course_count; j++) {
    //         if (strcmp(s->students[i].courses[j], course_id) == 0) {
    //             return -3; // 有学生选了该课程，不能删除
    //         }
    //     }
    // }
    Course *course = storage_find_course(s, course_id);
    if (course->enrollment_count > 0) {
        fprintf(stderr,"有学生选了该课程，不能删除\n");
        return -3;
    }
    
    // 从全局课程列表中移除
    for (int i = found_index; i < s->course_count - 1; i++) {
        s->courses[i] = s->courses[i + 1]; // 移动后续课程
    }
    s->course_count--;
    
    return 0; // 成功
}