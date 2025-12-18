#include <stdio.h>
#include <string.h>

// Khai bao cau truc Student luu thong tin sinh vien
typedef struct {
    int id;         // Ma so sinh vien
    char name[50];  // Ho ten sinh vien
    int age;        // Tuoi
    float gpa;      // Diem GPA
} Student;

// Ham ghi danh sach sinh vien cua 1 lop ra file (vd: classA.txt)
void saveClassToFile(const char *filename, Student students[], int n);

// Ham hien thi danh sach sinh vien tu file (doc va in ra man hinh)
void displayClassFromFile(const char *filename);

int main() {
    // Tao du lieu 3 lop, moi lop 15 sinh vien (du lieu mau, co the thay doi tuy y)
    Student classA[15] = {
        {1, "A_Student_01", 20, 3.2f},
        {2, "A_Student_02", 19, 2.8f},
        {3, "A_Student_03", 21, 3.5f},
        {4, "A_Student_04", 20, 3.0f},
        {5, "A_Student_05", 22, 2.9f},
        {6, "A_Student_06", 19, 3.7f},
        {7, "A_Student_07", 20, 3.1f},
        {8, "A_Student_08", 21, 2.6f},
        {9, "A_Student_09", 22, 3.8f},
        {10, "A_Student_10", 20, 3.3f},
        {11, "A_Student_11", 19, 2.5f},
        {12, "A_Student_12", 21, 3.9f},
        {13, "A_Student_13", 22, 3.4f},
        {14, "A_Student_14", 20, 2.7f},
        {15, "A_Student_15", 19, 3.0f}
    };

    Student classB[15] = {
        {1, "B_Student_01", 20, 2.4f},
        {2, "B_Student_02", 21, 3.0f},
        {3, "B_Student_03", 22, 3.2f},
        {4, "B_Student_04", 19, 2.9f},
        {5, "B_Student_05", 20, 3.6f},
        {6, "B_Student_06", 21, 3.1f},
        {7, "B_Student_07", 22, 2.8f},
        {8, "B_Student_08", 19, 3.7f},
        {9, "B_Student_09", 20, 2.5f},
        {10, "B_Student_10", 21, 3.3f},
        {11, "B_Student_11", 22, 3.9f},
        {12, "B_Student_12", 19, 2.7f},
        {13, "B_Student_13", 20, 3.4f},
        {14, "B_Student_14", 21, 2.6f},
        {15, "B_Student_15", 22, 3.8f}
    };

    Student classC[15] = {
        {1, "C_Student_01", 19, 3.0f},
        {2, "C_Student_02", 20, 3.5f},
        {3, "C_Student_03", 21, 2.9f},
        {4, "C_Student_04", 22, 3.1f},
        {5, "C_Student_05", 19, 2.6f},
        {6, "C_Student_06", 20, 3.8f},
        {7, "C_Student_07", 21, 3.2f},
        {8, "C_Student_08", 22, 2.7f},
        {9, "C_Student_09", 19, 3.6f},
        {10, "C_Student_10", 20, 2.8f},
        {11, "C_Student_11", 21, 3.3f},
        {12, "C_Student_12", 22, 3.9f},
        {13, "C_Student_13", 19, 2.4f},
        {14, "C_Student_14", 20, 3.1f},
        {15, "C_Student_15", 21, 3.7f}
    };

    // 1. Luu moi lop vao mot file rieng
    // classA -> classA.txt, classB -> classB.txt, classC -> classC.txt
    saveClassToFile("classA.txt", classA, 15);
    saveClassToFile("classB.txt", classB, 15);
    saveClassToFile("classC.txt", classC, 15);

    // 2. Cho nguoi dung nhap ten lop muon xem (vd: classA, classB, classC)
    char className[20];
    printf("Nhap ten lop muon hien thi (classA, classB, classC): ");
    // Su dung scanf voi %19s de tranh tran bo dem
    scanf("%19s", className);

    // 3. Chon file tuong ung dua tren ten lop nguoi dung nhap
    if (strcmp(className, "classA") == 0) {
        printf("\nDanh sach sinh vien lop classA (doc tu file classA.txt):\n");
        displayClassFromFile("classA.txt");
    } else if (strcmp(className, "classB") == 0) {
        printf("\nDanh sach sinh vien lop classB (doc tu file classB.txt):\n");
        displayClassFromFile("classB.txt");
    } else if (strcmp(className, "classC") == 0) {
        printf("\nDanh sach sinh vien lop classC (doc tu file classC.txt):\n");
        displayClassFromFile("classC.txt");
    } else {
        // Truong hop nhap sai ten lop
        printf("Ten lop khong hop le! Vui long chay lai chuong trinh va nhap classA, classB hoac classC.\n");
    }

    return 0;
}

// Ham luu danh sach sinh vien cua 1 lop ra file
void saveClassToFile(const char *filename, Student students[], int n) {
    // Mo file o che do ghi ("w" - ghi moi, xoa noi dung cu neu ton tai)
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        // Neu mo file that bai thi thong bao loi va thoat ham
        printf("Khong the mo file %s de ghi!\n", filename);
        return;
    }

    // Ghi tieu de bang vao file
    fprintf(f, "+-----+----------------------+-----+------+\n");
    fprintf(f, "| %-3s | %-20s | %-3s | %-4s |\n", "ID", "Name", "Age", "GPA");
    fprintf(f, "+-----+----------------------+-----+------+\n");

    // Ghi tung sinh vien trong mang ra file
    for (int i = 0; i < n; i++) {
        fprintf(f, "| %-3d | %-20s | %-3d | %-4.2f |\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }

    // Ghi dong ke ket thuc bang
    fprintf(f, "+-----+----------------------+-----+------+\n");

    // Dong file sau khi ghi xong
    fclose(f);

    // Thong bao da luu thanh cong
    printf("Da luu danh sach lop vao file %s\n", filename);
}

// Ham doc va hien thi danh sach sinh vien cua 1 lop tu file
void displayClassFromFile(const char *filename) {
    // Mo file o che do doc ("r")
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        // Neu khong mo duoc file thi thong bao loi va thoat ham
        printf("Khong the mo file %s de doc!\n", filename);
        return;
    }

    char line[256]; // Buffer de doc tung dong trong file

    // Doc lan luot tung dong den khi gap EOF (End Of File)
    while (fgets(line, sizeof(line), f) != NULL) {
        // In dong vua doc ra man hinh
        printf("%s", line);
    }

    // Dong file sau khi doc xong
    fclose(f);
}

