
TARGET = course_system
OBJS = main.o student.o teacher.o course.o storage.o menu.o

all: $(TARGET) view_data

view_data :  view_data.c storage.c student.c teacher.c course.c storage.h student.h teacher.h course.h
	gcc -o view_data view_data.c storage.c student.c teacher.c course.c

$(TARGET): $(OBJS)
	gcc -o $@ $^

main.o: main.c storage.h menu.h
student.o: student.c student.h
teacher.o: teacher.c teacher.h
course.o: course.c course.h
storage.o: storage.c storage.h student.h teacher.h course.h
menu.o: menu.c menu.h storage.h

clean:
	rm -f $(OBJS) $(TARGET) system.dat

.PHONY: all clean