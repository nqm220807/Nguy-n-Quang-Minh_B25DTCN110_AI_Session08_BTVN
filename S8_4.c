#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Khai bao ham luu danh sach sinh vien ra file
void saveToFile(Student students[], int n);
// Khai bao ham hien thi danh sach sinh vien tu file
void displayFromFile();

int main() {
    Student students[5];
    int n;

    printf("Nhap so luong sinh vien (toi da 5): ");
    scanf("%d", &n);
    getchar();

    if (n < 1 || n > 5) {
        printf("So luong khong hop le!\n");
        return 0;
    }

    // Nhap thong tin sinh vien
    for (int i = 0; i < n; i++) {
        printf("\nNhap thong tin sinh vien thu %d:\n", i + 1);

        printf("ID: ");
        scanf("%d", &students[i].id);
        getchar();

        printf("Ho va ten: ");
        fgets(students[i].name, sizeof(students[i].name), stdin);
        students[i].name[strcspn(students[i].name, "\n")] = '\0';

        printf("Tuoi: ");
        scanf("%d", &students[i].age);

        printf("GPA: ");
        scanf("%f", &students[i].gpa);
        getchar();
    }

    printf("+-----+----------------------+-----+------+\n");
    printf("| %-3s | %-20s | %-3s | %-4s |\n", "ID", "Name", "Age", "GPA");
    printf("+-----+----------------------+-----+------+\n");

    // In danh sách sinh viên
    for (int i = 0; i < n; i++) {
        printf("| %-3d | %-20s | %-3d | %-4.2f |\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }
    printf("+-----+----------------------+-----+------+\n");

    // Luu danh sach sinh vien ra file
    saveToFile(students, n);

    // Hien thi lai noi dung file ra man hinh
    printf("\nNoi dung duoc doc tu file:\n");
    displayFromFile();

    return 0;
}

// Dinh nghia ham saveToFile ben duoi ham main
void saveToFile(Student students[], int n) {
    // Neu danh sach rong thi khong luu, thong bao cho nguoi dung
    if (n <= 0) {
        printf("Danh sach sinh vien rong, khong co du lieu de luu!\n");
        return;
    }

    FILE *f = fopen("students.txt", "w");
    if (f == NULL) {
        printf("Khong the mo file de ghi!\n");
        return;
    }

    // Ghi tieu de bang vao file
    fprintf(f, "+-----+----------------------+-----+------+\n");
    fprintf(f, "| %-3s | %-20s | %-3s | %-4s |\n", "ID", "Name", "Age", "GPA");
    fprintf(f, "+-----+----------------------+-----+------+\n");

    // Ghi danh sach sinh vien vao file
    for (int i = 0; i < n; i++) {
        fprintf(f, "| %-3d | %-20s | %-3d | %-4.2f |\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }
    fprintf(f, "+-----+----------------------+-----+------+\n");

    fclose(f);
    printf("Da luu danh sach sinh vien vao file students.txt\n");
}

// Dinh nghia ham hien thi danh sach sinh vien tu file
void displayFromFile() {
    FILE *f = fopen("students.txt", "r");
    if (f == NULL) {
        printf("Khong the mo file de doc!\n");
        return;
    }

    char line[256];
    // Doc tung dong trong file va in ra man hinh
    while (fgets(line, sizeof(line), f) != NULL) {
        printf("%s", line);
    }

    fclose(f);
}
