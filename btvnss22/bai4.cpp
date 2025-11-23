#include <stdio.h>
#include <string.h>

typedef struct {
    int d, m, y;
} Date;

typedef struct {
    char code[20];
    char customer[50];
    Date date;
    double total;
    char status[20];
} Order;

void trim(char *s) {
    s[strcspn(s, "\n")] = '\0';
}

void inputOrder(Order a[], int *n) {
    getchar();

    printf("Ma don: ");
    fgets(a[*n].code, sizeof(a[*n].code), stdin); trim(a[*n].code);

    printf("Khach hang: ");
    fgets(a[*n].customer, sizeof(a[*n].customer), stdin); trim(a[*n].customer);

    printf("Ngay dat (d m y): ");
    scanf("%d %d %d", &a[*n].date.d, &a[*n].date.m, &a[*n].date.y);

    printf("Tong tien: ");
    scanf("%lf", &a[*n].total);
    getchar();

    printf("Trang thai: ");
    fgets(a[*n].status, sizeof(a[*n].status), stdin); trim(a[*n].status);

    (*n)++;
    printf(">> Da them!\n");
}

void showOrders(Order a[], int n) {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    printf("\n=== DANH SACH DON HANG ===\n");
    for (int i = 0; i < n; i++) {
        printf("%s - %s - %02d/%02d/%04d - %.2lf - %s\n",
               a[i].code, a[i].customer,
               a[i].date.d, a[i].date.m, a[i].date.y,
               a[i].total, a[i].status);
    }
}

void updateStatus(Order a[], int n) {
    getchar();
    char code[20];

    printf("Ma don: ");
    fgets(code, sizeof(code), stdin); trim(code);

    for (int i = 0; i < n; i++) {
        if (strcmp(a[i].code, code) == 0) {
            printf("Trang thai moi: ");
            fgets(a[i].status, sizeof(a[i].status), stdin);
            trim(a[i].status);

            printf(">> Da cap nhat!\n");
            return;
        }
    }
    printf("Khong tim thay!\n");
}

void deleteOrder(Order a[], int *n) {
    getchar();
    char code[20];

    printf("Ma don can xoa: ");
    fgets(code, sizeof(code), stdin); trim(code);

    for (int i = 0; i < *n; i++) {
        if (strcmp(a[i].code, code) == 0) {
            for (int j = i; j < *n - 1; j++)
                a[j] = a[j + 1];

            (*n)--;
            printf(">> Da xoa!\n");
            return;
        }
    }
    printf("Khong tim thay!\n");
}

void sortOrders(Order a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (a[i].total > a[j].total) {
                Order t = a[i];
                a[i] = a[j];
                a[j] = t;
            }

    printf(">> Da sap xep theo tong tien!\n");
}

void searchOrder(Order a[], int n) {
    getchar();
    char code[20];

    printf("Nhap ma can tim: ");
    fgets(code, sizeof(code), stdin); trim(code);

    for (int i = 0; i < n; i++) {
        if (strcmp(a[i].code, code) == 0) {
            printf(">> %s - %s - %.2lf - %s\n",
                   a[i].code, a[i].customer, a[i].total, a[i].status);
            return;
        }
    }

    printf("Khong tim thay!\n");
}

int main() {
    Order a[100];
    int n = 0, ch;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Nhap don hang\n");
        printf("2. Hien thi\n");
        printf("3. Cap nhat trang thai\n");
        printf("4. Xoa\n");
        printf("5. Sap xep\n");
        printf("6. Tim kiem\n");
        printf("7. Thoat\n");
        printf("Chon: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: inputOrder(a, &n); break;
            case 2: showOrders(a, n); break;
            case 3: updateStatus(a, n); break;
            case 4: deleteOrder(a, &n); break;
            case 5: sortOrders(a, n); break;
            case 6: searchOrder(a, n); break;
            case 7: printf("Thoat!\n"); break;
            default: printf("Lua chon sai!\n");
        }

    } while (ch != 7);

    return 0;
}

