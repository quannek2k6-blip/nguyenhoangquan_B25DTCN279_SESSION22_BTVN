#include <stdio.h>
#include <string.h>

typedef struct {
    int d, m, y;
} Birthday;

typedef struct {
    char id[20];
    char name[50];
    Birthday birth;
    char address[100];
    char phone[20];
} Student;

void clear(char *s) {
    s[strcspn(s, "\n")] = '\0';
}

void inputStudents(Student a[], int *n) {
    printf("Nhap so sinh vien: ");
    scanf("%d", n);
    getchar();

    for (int i = 0; i < *n; i++) {
        printf("\n-- Sinh vien %d --\n", i + 1);

        printf("Ma SV: ");
        fgets(a[i].id, sizeof(a[i].id), stdin); clear(a[i].id);

        printf("Ho ten: ");
        fgets(a[i].name, sizeof(a[i].name), stdin); clear(a[i].name);

        printf("Ngay sinh (d m y): ");
        scanf("%d %d %d", &a[i].birth.d, &a[i].birth.m, &a[i].birth.y);
        getchar();

        printf("Dia chi: ");
        fgets(a[i].address, sizeof(a[i].address), stdin); clear(a[i].address);

        printf("SDT: ");
        fgets(a[i].phone, sizeof(a[i].phone), stdin); clear(a[i].phone);
    }
}

void showStudents(Student a[], int n) {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    printf("\n=========== DANH SACH SV ===========\n");
    for (int i = 0; i < n; i++) {
        printf("%s - %s - %02d/%02d/%04d - %s - %s\n",
               a[i].id, a[i].name,
               a[i].birth.d, a[i].birth.m, a[i].birth.y,
               a[i].address, a[i].phone);
    }
}

int addStudent(Student a[], int n) {
    getchar();
    Student s;

    printf("Ma SV: ");
    fgets(s.id, sizeof(s.id), stdin); clear(s.id);

    printf("Ho ten: ");
    fgets(s.name, sizeof(s.name), stdin); clear(s.name);

    printf("Ngay sinh: ");
    scanf("%d %d %d", &s.birth.d, &s.birth.m, &s.birth.y);
    getchar();

    printf("Dia chi: ");
    fgets(s.address, sizeof(s.address), stdin); clear(s.address);

    printf("SDT: ");
    fgets(s.phone, sizeof(s.phone), stdin); clear(s.phone);

    a[n] = s;
    printf(">> Da them!\n");
    return n + 1;
}

int deleteStudent(Student a[], int n) {
    getchar();
    char id[20];

    printf("Nhap ma can xoa: ");
    fgets(id, sizeof(id), stdin);
    clear(id);

    for (int i = 0; i < n; i++) {
        if (strcmp(a[i].id, id) == 0) {
            for (int j = i; j < n - 1; j++)
                a[j] = a[j + 1];
            printf(">> Da xoa!\n");
            return n - 1;
        }
    }

    printf("Khong tim thay!\n");
    return n;
}

void updateStudent(Student a[], int n) {
    getchar();
    char id[20];

    printf("Nhap ma can cap nhat: ");
    fgets(id, sizeof(id), stdin);
    clear(id);

    for (int i = 0; i < n; i++) {
        if (strcmp(a[i].id, id) == 0) {
            printf("Ho ten moi: ");
            fgets(a[i].name, sizeof(a[i].name), stdin); clear(a[i].name);

            printf("Ngay sinh moi: ");
            scanf("%d %d %d", &a[i].birth.d, &a[i].birth.m, &a[i].birth.y);
            getchar();

            printf("Dia chi moi: ");
            fgets(a[i].address, sizeof(a[i].address), stdin); clear(a[i].address);

            printf("SDT moi: ");
            fgets(a[i].phone, sizeof(a[i].phone), stdin); clear(a[i].phone);

            printf(">> Cap nhat thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay!\n");
}

void sortStudents(Student a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (strcmp(a[i].name, a[j].name) > 0) {
                Student t = a[i];
                a[i] = a[j];
                a[j] = t;
            }

    printf(">> Da sap xep!\n");
}

void searchStudent(Student a[], int n) {
    getchar();
    char id[20];

    printf("Nhap ma can tim: ");
    fgets(id, sizeof(id), stdin); clear(id);

    for (int i = 0; i < n; i++) {
        if (strcmp(a[i].id, id) == 0) {
            printf(">> %s - %s - %02d/%02d/%04d\n",
                   a[i].id, a[i].name,
                   a[i].birth.d, a[i].birth.m, a[i].birth.y);
            return;
        }
    }

    printf("Khong tim thay!\n");
}

int main() {
    Student a[100];
    int n = 0, ch;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Nhap danh sach\n");
        printf("2. Hien thi\n");
        printf("3. Them\n");
        printf("4. Xoa\n");
        printf("5. Cap nhat\n");
        printf("6. Sap xep\n");
        printf("7. Tim kiem\n");
        printf("8. Thoat\n");
        printf("Chon: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: inputStudents(a, &n); break;
            case 2: showStudents(a, n); break;
            case 3: n = addStudent(a, n); break;
            case 4: n = deleteStudent(a, n); break;
            case 5: updateStudent(a, n); break;
            case 6: sortStudents(a, n); break;
            case 7: searchStudent(a, n); break;
            case 8: printf("Thoat!\n"); break;
            default: printf("Lua chon sai!\n");
        }

    } while (ch != 8);

    return 0;
}

