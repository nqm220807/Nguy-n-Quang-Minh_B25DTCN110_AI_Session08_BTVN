#include <stdio.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

float calculateAverageGPA(Student students[], int n) {
    if (n <= 0) {
        printf("Danh sach sinh vien rong, khong the tinh GPA trung binh!\n");
        return -1.0f;
    }
    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += students[i].gpa;
    }
    return sum / n;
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
    float avg = calculateAverageGPA(students, n);
    if (avg >= 0)
        printf("GPA trung binh cua 10 sinh vien la: %.2f\n", avg);

    // Test tru?ng h?p danh sách r?ng
    Student none[0];
    calculateAverageGPA(none, 0);

    return 0;
}

