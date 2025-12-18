/*Prompt: Hãy viet chuong trình C quan lý sinh viên. Yêu cau:
- Tao struct Student(id,name,age,gpa)
- Tao 3 sinh viên có s?n và in danh sách ra màn hình duoi dang bang
- thêm các dau phân chia cot de cho tham my hon*/

#include <stdio.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

int main() {
    Student students[3] = {
        {1, "Nguyen Van A", 20, 3.2},
        {2, "Tran Thi B",   21, 3.6},
        {3, "Le Van C",     19, 2.9}
    };

    // In tiêu d? b?ng v?i c?t phân cách
    printf("+-----+----------------------+-----+------+\n");
    printf("| %-3s | %-20s | %-3s | %-4s |\n", "ID", "Name", "Age", "GPA");
    printf("+-----+----------------------+-----+------+\n");

    // In danh sách sinh viên
    for (int i = 0; i < 3; i++) {
        printf("| %-3d | %-20s | %-3d | %-4.2f |\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }
    printf("+-----+----------------------+-----+------+\n");

    return 0;
}
