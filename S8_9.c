#include <stdio.h>
#include <string.h>

// Khai bao cau truc Student luu thong tin sinh vien
typedef struct {
    int id;         // Ma so sinh vien
    char name[50];  // Ho ten sinh vien
    int age;        // Tuoi
    float gpa;      // Diem GPA
} Student;

// Ham them sinh vien moi vao mot mang sinh vien
// - Kiem tra trung ID, neu trung thi bao loi va cho nhap lai
// - Neu mang day (n == maxSize) thi bao loi
int addStudent(Student students[], int *n, int maxSize);

// Ham xoa sinh vien theo ID
// - Neu danh sach rong thi bao loi
// - Neu ID khong ton tai thi bao loi va cho nhap lai
int deleteStudent(Student students[], int *n);

// Ham hien thi danh sach sinh vien hien tai
void printStudents(Student students[], int n);

int main() {
    // Tao du lieu gia lap 10 sinh vien khac nhau
    Student students[50] = {
        {1, "Nguyen Van A", 20, 3.2f},
        {2, "Tran Thi B",   21, 3.8f},
        {3, "Le Van C",     19, 2.9f},
        {4, "Pham Thi D",   22, 3.5f},
        {5, "Hoang Van E",  20, 3.0f},
        {6, "Do Thi F",     21, 2.7f},
        {7, "Bui Van G",    23, 3.9f},
        {8, "Vu Thi H",     19, 2.5f},
        {9, "Dang Van I",   20, 3.3f},
        {10, "Ngo Thi K",   22, 3.1f}
    };
    int n = 10;          // So luong sinh vien hien co
    int maxSize = 50;    // Kich thuoc toi da cua mang

    int choice;

    // Hien thi danh sach ban dau
    printf("Danh sach sinh vien ban dau:\n");
    printStudents(students, n);

    while (1) {
        printf("\n===== MENU =====\n");
        printf("1. Them sinh vien moi\n");
        printf("2. Xoa sinh vien theo ID\n");
        printf("3. Thoat\n");
        printf("Nhap lua chon: ");

        if (scanf("%d", &choice) != 1) {
            printf("Lua chon khong hop le!\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            continue;
        }

        if (choice == 1) {
            // Them sinh vien moi
            if (addStudent(students, &n, maxSize)) {
                printf("\nDanh sach sau khi THEM sinh vien:\n");
                printStudents(students, n);
            }
        } else if (choice == 2) {
            // Xoa sinh vien theo ID
            if (deleteStudent(students, &n)) {
                printf("\nDanh sach sau khi XOA sinh vien:\n");
                printStudents(students, n);
            }
        } else if (choice == 3) {
            // Thoat chuong trinh
            printf("Thoat chuong trinh.\n");
            break;
        } else {
            printf("Lua chon khong hop le! Vui long chon 1, 2 hoac 3.\n");
        }
    }

    return 0;
}

// Ham them sinh vien moi vao mot mang sinh vien
int addStudent(Student students[], int *n, int maxSize) {
    // Neu mang day thi khong the them moi
    if (*n >= maxSize) {
        printf("Danh sach da day, khong the them sinh vien moi!\n");
        return 0;
    }

    Student newStudent;

    // Vong lap de nhap ID, neu trung thi bat nhap lai
    while (1) {
        int duplicate = 0;

        printf("Nhap ID sinh vien moi: ");
        if (scanf("%d", &newStudent.id) != 1) {
            printf("Nhap ID khong hop le!\n");
            // Xoa bo dem nhap
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            continue;
        }

        // Kiem tra trung ID
        for (int i = 0; i < *n; i++) {
            if (students[i].id == newStudent.id) {
                duplicate = 1;
                break;
            }
        }

        if (duplicate) {
            printf("ID da ton tai, vui long nhap ID khac!\n");
            continue; // quay lai nhap ID moi
        }

        break; // ID hop le, thoat vong lap
    }

    // Xoa ky tu xuong dong con lai sau khi nhap ID
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}

    // Nhap ho ten (co the co dau cach)
    printf("Nhap ho ten sinh vien: ");
    if (fgets(newStudent.name, sizeof(newStudent.name), stdin) == NULL) {
        printf("Loi khi nhap ten!\n");
        return 0;
    }
    // Xoa ky tu '\n' neu co
    newStudent.name[strcspn(newStudent.name, "\n")] = '\0';

    // Nhap tuoi
    printf("Nhap tuoi: ");
    if (scanf("%d", &newStudent.age) != 1) {
        printf("Nhap tuoi khong hop le!\n");
        while ((c = getchar()) != '\n' && c != EOF) {}
        return 0;
    }

    // Nhap GPA
    printf("Nhap GPA: ");
    if (scanf("%f", &newStudent.gpa) != 1) {
        printf("Nhap GPA khong hop le!\n");
        while ((c = getchar()) != '\n' && c != EOF) {}
        return 0;
    }

    // Them sinh vien moi vao cuoi mang
    students[*n] = newStudent;
    (*n)++;

    printf("Da them sinh vien moi thanh cong!\n");
    return 1;
}

// Ham xoa sinh vien theo ID
int deleteStudent(Student students[], int *n) {
    // Neu danh sach rong thi bao loi
    if (*n <= 0) {
        printf("Danh sach sinh vien rong, khong co du lieu de xoa!\n");
        return 0;
    }

    int id;
    int index = -1;

    // Vong lap nhap ID can xoa, neu khong ton tai thi nhap lai
    while (1) {
        printf("Nhap ID sinh vien can xoa: ");
        if (scanf("%d", &id) != 1) {
            printf("Nhap ID khong hop le!\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            continue;
        }

        // Tim vi tri sinh vien co ID tuong ung
        index = -1;
        for (int i = 0; i < *n; i++) {
            if (students[i].id == id) {
                index = i;
                break;
            }
        }

        if (index == -1) {
            printf("Khong tim thay sinh vien co ID = %d, vui long nhap lai!\n", id);
            continue; // cho nhap lai ID
        }

        break; // tim thay, thoat vong lap
    }

    // Dich cac phan tu sau index len mot vi tri de xoa sinh vien
    for (int i = index; i < *n - 1; i++) {
        students[i] = students[i + 1];
    }
    (*n)--;

    printf("Da xoa sinh vien co ID = %d thanh cong!\n", id);
    return 1;
}

// Ham hien thi danh sach sinh vien
void printStudents(Student students[], int n) {
    if (n <= 0) {
        printf("Danh sach sinh vien hien dang rong!\n");
        return;
    }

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

