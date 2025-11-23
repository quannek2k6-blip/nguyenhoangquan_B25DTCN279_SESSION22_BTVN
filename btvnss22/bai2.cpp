#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    char phone[15];
    char email[50];
} Contact;

void clearNewline(char *s) {
    s[strcspn(s, "\n")] = '\0';
}

void addContact(Contact list[], int *n) {
    getchar();

    printf("Nhap ten: ");
    fgets(list[*n].name, sizeof(list[*n].name), stdin);
    clearNewline(list[*n].name);

    printf("Nhap so dien thoai: ");
    fgets(list[*n].phone, sizeof(list[*n].phone), stdin);
    clearNewline(list[*n].phone);

    printf("Nhap email: ");
    fgets(list[*n].email, sizeof(list[*n].email), stdin);
    clearNewline(list[*n].email);

    (*n)++;
    printf(">> Da them lien he!\n");
}

void showContacts(Contact list[], int n) {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    printf("\n========== DANH SACH LIEN HE ==========\n");
    printf("%-3s %-20s %-12s %-25s\n", "STT", "Ten", "SDT", "Email");

    for (int i = 0; i < n; i++) {
        printf("%-3d %-20s %-12s %-25s\n",
               i + 1, list[i].name, list[i].phone, list[i].email);
    }
}

void searchByName(Contact list[], int n) {
    getchar();

    char name[50];
    printf("Nhap ten can tim: ");
    fgets(name, sizeof(name), stdin);
    clearNewline(name);

    for (int i = 0; i < n; i++) {
        if (strcmp(list[i].name, name) == 0) {
            printf(">> Tim thay:\n");
            printf("Ten: %s\nSDT: %s\nEmail: %s\n",
                   list[i].name, list[i].phone, list[i].email);
            return;
        }
    }

    printf("Khong tim thay!\n");
}

void deleteByName(Contact list[], int *n) {
    getchar();

    char name[50];
    printf("Nhap ten can xoa: ");
    fgets(name, sizeof(name), stdin);
    clearNewline(name);

    for (int i = 0; i < *n; i++) {
        if (strcmp(list[i].name, name) == 0) {
            for (int j = i; j < *n - 1; j++)
                list[j] = list[j + 1];
            (*n)--;

            printf(">> Da xoa!\n");
            return;
        }
    }

    printf("Khong tim thay!\n");
}

int main() {
    Contact list[100];
    int n = 0, choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Them lien he\n");
        printf("2. Hien thi danh sach\n");
        printf("3. Tim theo ten\n");
        printf("4. Xoa theo ten\n");
        printf("5. Thoat\n");
        printf("Chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addContact(list, &n); break;
            case 2: showContacts(list, n); break;
            case 3: searchByName(list, n); break;
            case 4: deleteByName(list, &n); break;
            case 5: printf("Thoat chuong trinh!\n"); break;
            default: printf("Lua chon sai!\n");
        }

    } while (choice != 5);

    return 0;
}

