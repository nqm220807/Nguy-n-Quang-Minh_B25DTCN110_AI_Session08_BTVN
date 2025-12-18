#include <stdio.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Ham sap xep GPA giam dan va hien thi danh sach truoc/sau
void sortByGpaDesc(Student students[], int n) {
    if (n <= 0) {
        printf("Danh sach sinh vien rong, khong the sap xep!\n");
        return;
    }

    // Hien thi danh sach TRUOC khi sap xep
    printf("Danh sach sinh vien TRUOC khi sap xep theo GPA:\n");
    printf("+-----+----------------------+-----+------+\n");
    printf("| %-3s | %-20s | %-3s | %-4s |\n", "ID", "Name", "Age", "GPA");
    printf("+-----+----------------------+-----+------+\n");
    for (int i = 0; i < n; i++) {
        printf("| %-3d | %-20s | %-3d | %-4.2f |\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }
    printf("+-----+----------------------+-----+------+\n");

    // Sap xep GPA giam dan (bubble sort don gian)
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (students[j].gpa > students[i].gpa) {
                Student tmp = students[i];
                students[i] = students[j];
                students[j] = tmp;
            }
        }
    }

    // Hien thi danh sach SAU khi sap xep
    printf("\nDanh sach sinh vien SAU khi sap xep GPA giam dan:\n");
    printf("+-----+----------------------+-----+------+\n");
    printf("| %-3s | %-20s | %-3s | %-4s |\n", "ID", "Name", "Age", "GPA");
    printf("+-----+----------------------+-----+------+\n");
    for (int i = 0; i < n; i++) {
        printf("| %-3d | %-20s | %-3d | %-4.2f |\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }
    printf("+-----+----------------------+-----+------+\n");
}

int main() {
    // T?o 10 sinh viên gi? l?p v?i các di?m GPA khác nhau
    Student students[10] = {
        {1, "Nguyen Van A", 20, 3.2f},
        {2, "Tran Thi B", 21, 3.8f},
        {3, "Le Van C", 22, 2.5f},
        {4, "Pham Thi D", 20, 3.1f},
        {5, "Hoang Van E", 23, 2.9f},
        {6, "Do Thi F", 21, 3.5f},
        {7, "Nguyen Van G", 22, 4.0f},
        {8, "Bui Thi H", 20, 2.7f},
        {9, "Pham Van I", 23, 3.6f},
        {10, "Le Thi K", 21, 3.0f}
    };

    int n = 10;

    // Goi ham sap xep va hien thi truoc/sau
    sortByGpaDesc(students, n);

    return 0;
}

