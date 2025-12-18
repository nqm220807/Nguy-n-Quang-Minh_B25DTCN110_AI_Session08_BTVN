#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

/* ===== KHAI BAO HAM ===== */
void printStudents(Student students[], int n);
void sortByGpaDesc(Student students[], int n);
void saveToFile(Student students[], int n);
void displayFromFile();
void searchById(Student students[], int n);
void deleteStudent(Student students[], int *n);
void addStudents(Student students[], int *n);

/* ===== MAIN ===== */
int main() {
    Student students[50] = {
        {1,  "Nguyen Van A", 20, 3.2f},
        {2,  "Tran Thi B",   21, 3.8f},
        {3,  "Le Van C",     19, 2.9f},
        {4,  "Pham Thi D",   22, 3.5f},
        {5,  "Hoang Van E",  20, 3.0f},
        {6,  "Do Thi F",     21, 2.7f},
        {7,  "Bui Van G",    23, 3.9f},
        {8,  "Vu Thi H",     19, 2.5f},
        {9,  "Dang Van I",   20, 3.3f},
        {10, "Ngo Thi K",    22, 3.1f}
    };
    int n = 10;
    int choice;

    while (1) {
        printf("\n===== MENU QUAN LY SINH VIEN =====\n");
        printf("1. Nhap sinh vien\n");
        printf("2. In danh sach\n");
        printf("3. Sap xep \n");
        printf("4. Ghi vao file students.txt\n");
        printf("5. Doc file students.txt\n");
        printf("6. Tim kiem sinh vien\n");
        printf("7. Xoa sinh vien\n");
        printf("0. Thoat\n");
        printf("==================================\n");
        printf("Nhap lua chon: ");

        if (scanf("%d", &choice) != 1) {
            printf("Lua chon khong hop le!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1: 
				addStudents(students, &n); 
				break;
            case 2: 
				printStudents(students, n); 
				break;
            case 3: 
				sortByGpaDesc(students, n); 
				break;
            case 4: 
				saveToFile(students, n); 
				break;
            case 5: 
				displayFromFile(); 
				break;
            case 6: 
				searchById(students, n); 
				break;
            case 7: 
				deleteStudent(students, &n); 
				break;
            case 0: 
				printf("Thoat chuong trinh.\n"); 
				return 0;
            default: 
				printf("Lua chon khong hop le!\n");
        }
    }
}

/* ===== CAC HAM ===== */

void addStudents(Student students[], int *n) {
    int count;

    if (*n >= 50) {
        printf("Danh sach da day!\n");
        return;
    }

    printf("Nhap so luong sinh vien muon them: ");
    scanf("%d", &count);

    if (count <= 0) {
        printf("So luong khong hop le!\n");
        return;
    }

    if (*n + count > 50) {
        count = 50 - *n;
        printf("Chi co the them toi da %d sinh vien.\n", count);
    }

    for (int k = 0; k < count; k++) {
        Student s;
        int duplicate;

        printf("\n--- Sinh vien thu %d ---\n", k + 1);

        /* NHAP ID - BAT NHAP LAI NEU TRUNG */
        while (1) {
            printf("Nhap ID: ");
            scanf("%d", &s.id);

            if (s.id < 0) {
                printf("ID khong hop le!\n");
                continue;
            }

            duplicate = 0;
            for (int i = 0; i < *n; i++) {
                if (students[i].id == s.id) {
                    duplicate = 1;
                    break;
                }
            }

            if (duplicate)
                printf("ID da ton tai, vui long nhap lai!\n");
            else
                break;
        }

        getchar();
        printf("Nhap ten: ");
        fgets(s.name, sizeof(s.name), stdin);
        s.name[strcspn(s.name, "\n")] = '\0';

        printf("Nhap tuoi: ");
        scanf("%d", &s.age);

        printf("Nhap GPA: ");
        scanf("%f", &s.gpa);

        students[*n] = s;
        (*n)++;
    }

    printf("Da them sinh vien thanh cong!\n");
}

void searchById(Student students[], int n) {
    if (n <= 0) {
        printf("Danh sach rong!\n");
        return;
    }

    int id, found;

    while (1) {
        printf("Nhap ID can tim: ");
        scanf("%d", &id);

        found = 0;
        for (int i = 0; i < n; i++) {
            if (students[i].id == id) {
                printf("\nTim thay sinh vien:\n");
                printf("+-----+----------------------+-----+------+\n");
                printf("| %-3s | %-20s | %-3s | %-4s |\n", "ID", "Name", "Age", "GPA");
                printf("+-----+----------------------+-----+------+\n");
                printf("| %-3d | %-20s | %-3d | %-4.2f |\n",
                       students[i].id,
                       students[i].name,
                       students[i].age,
                       students[i].gpa);
                printf("+-----+----------------------+-----+------+\n");
                found = 1;
                break;
            }
        }

        if (found) break;
        printf("Khong tim thay ID. Vui long nhap lai!\n");
    }
}

void deleteStudent(Student students[], int *n) {
    if (*n <= 0) {
        printf("Danh sach rong!\n");
        return;
    }

    int id, index;

    while (1) {
        printf("Nhap ID can xoa: ");
        scanf("%d", &id);

        index = -1;
        for (int i = 0; i < *n; i++) {
            if (students[i].id == id) {
                index = i;
                break;
            }
        }

        if (index != -1) break;
        printf("Khong tim thay ID. Vui long nhap lai!\n");
    }

    for (int i = index; i < *n - 1; i++) {
        students[i] = students[i + 1];
    }

    (*n)--;
    printf("Da xoa sinh vien co ID = %d\n", id);
}

/* CAC HAM KHAC GIU NGUYEN */

void printStudents(Student students[], int n) {
    if (n <= 0) {
        printf("Danh sach rong!\n");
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

void sortByGpaDesc(Student students[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (students[j].gpa > students[i].gpa) {
                Student t = students[i];
                students[i] = students[j];
                students[j] = t;
            }

    printStudents(students, n);
}

void saveToFile(Student students[], int n) {
    FILE *f = fopen("students.txt", "w");
    if (!f) return;

    fprintf(f, "+-----+----------------------+-----+------+\n");
    fprintf(f, "| %-3s | %-20s | %-3s | %-4s |\n", "ID", "Name", "Age", "GPA");
    fprintf(f, "+-----+----------------------+-----+------+\n");

    for (int i = 0; i < n; i++)
        fprintf(f, "| %-3d | %-20s | %-3d | %-4.2f |\n",
                students[i].id, students[i].name,
                students[i].age, students[i].gpa);

    fprintf(f, "+-----+----------------------+-----+------+\n");
    fclose(f);
}

void displayFromFile() {
    FILE *f = fopen("students.txt", "r");
    if (!f) return;

    char line[256];
    while (fgets(line, sizeof(line), f))
        printf("%s", line);

    fclose(f);
}

