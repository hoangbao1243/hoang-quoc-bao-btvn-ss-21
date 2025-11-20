#include <stdio.h>
#include <string.h>

#define MAX 100

struct Book {
    char id[20];       
    char title[100];   
    char author[50];   
    float price;       
    char category[50]; 
};

void displayBooks(struct Book books[], int n) {
    printf("\n--- Danh sach sach ---\n");
    for (int i = 0; i < n; i++) {
        printf("Sach %d:\n", i + 1);
        printf("Ma sach: %s\n", books[i].id);
        printf("Ten sach: %s\n", books[i].title);
        printf("Tac gia: %s\n", books[i].author);
        printf("Gia tien: %.2f\n", books[i].price);
        printf("The loai: %s\n", books[i].category);
        printf("-----------------------------\n");
    }
}

void addBookAt(struct Book books[], int *n, struct Book newBook, int pos) {
    if (pos < 0 || pos > *n) {
        printf("Vi tri khong hop le!\n");
        return;
    }
    for (int i = *n; i > pos; i--) {
        books[i] = books[i - 1];
    }
    books[pos] = newBook;
    (*n)++;
}

void deleteBookById(struct Book books[], int *n, char id[]) {
    int found = 0;
    for (int i = 0; i < *n; i++) {
        if (strcmp(books[i].id, id) == 0) {
            for (int j = i; j < *n - 1; j++) {
                books[j] = books[j + 1];
            }
            (*n)--;
            found = 1;
            printf("Da xoa sach co ma %s\n", id);
            break;
        }
    }
    if (!found) printf("Khong tim thay sach co ma %s\n", id);
}

void updateBookById(struct Book books[], int n, char id[]) {
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(books[i].id, id) == 0) {
            printf("Nhap ten sach moi: ");
            getchar();
            fgets(books[i].title, sizeof(books[i].title), stdin);
            printf("Nhap tac gia moi: ");
            fgets(books[i].author, sizeof(books[i].author), stdin);
            printf("Nhap gia tien moi: ");
            scanf("%f", &books[i].price);
            getchar();
            printf("Nhap the loai moi: ");
            fgets(books[i].category, sizeof(books[i].category), stdin);
            found = 1;
            printf("Da cap nhat thong tin sach!\n");
            break;
        }
    }
    if (!found) printf("Khong tim thay sach co ma %s\n", id);
}

void sortBooksByPrice(struct Book books[], int n, int ascending) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((ascending && books[i].price > books[j].price) ||
                (!ascending && books[i].price < books[j].price)) {
                struct Book temp = books[i];
                books[i] = books[j];
                books[j] = temp;
            }
        }
    }
    printf("Da sap xep sach theo gia %s!\n", ascending ? "tang dan" : "giam dan");
}

void searchBookByTitle(struct Book books[], int n, char title[]) {
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strstr(books[i].title, title) != NULL) {
            printf("\nTim thay sach:\n");
            printf("Ma sach: %s\n", books[i].id);
            printf("Ten sach: %s\n", books[i].title);
            printf("Tac gia: %s\n", books[i].author);
            printf("Gia tien: %.2f\n", books[i].price);
            printf("The loai: %s\n", books[i].category);
            found = 1;
        }
    }
    if (!found) printf("Khong tim thay sach co ten chua '%s'\n", title);
}

int main() {
    struct Book books[MAX];
    int n = 0;
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Nhap so luong va thong tin sach\n");
        printf("2. Hien thi thong tin sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ma sach\n");
        printf("5. Cap nhat thong tin sach theo ma sach\n");
        printf("6. Sap xep sach theo gia (tang/giam)\n");
        printf("7. Tim kiem sach theo ten sach\n");
        printf("8. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Nhap so luong sach: ");
            scanf("%d", &n);
            getchar();
            for (int i = 0; i < n; i++) {
                printf("Nhap thong tin sach thu %d:\n", i + 1);
                printf("Ma sach: ");
                fgets(books[i].id, sizeof(books[i].id), stdin);
                printf("Ten sach: ");
                fgets(books[i].title, sizeof(books[i].title), stdin);
                printf("Tac gia: ");
                fgets(books[i].author, sizeof(books[i].author), stdin);
                printf("Gia tien: ");
                scanf("%f", &books[i].price);
                getchar();
                printf("The loai: ");
                fgets(books[i].category, sizeof(books[i].category), stdin);
            }
        } else if (choice == 2) {
            displayBooks(books, n);
        } else if (choice == 3) {
            struct Book newBook;
            getchar();
            printf("Nhap thong tin sach moi:\n");
            printf("Ma sach: ");
            fgets(newBook.id, sizeof(newBook.id), stdin);
            printf("Ten sach: ");
            fgets(newBook.title, sizeof(newBook.title), stdin);
            printf("Tac gia: ");
            fgets(newBook.author, sizeof(newBook.author), stdin);
            printf("Gia tien: ");
            scanf("%f", &newBook.price);
            getchar();
            printf("The loai: ");
            fgets(newBook.category, sizeof(newBook.category), stdin);

            int pos;
            printf("Nhap vi tri muon them: ");
            scanf("%d", &pos);
            addBookAt(books, &n, newBook, pos);
        } else if (choice == 4) {
            char id[20];
            getchar();
            printf("Nhap ma sach can xoa: ");
            fgets(id, sizeof(id), stdin);
            deleteBookById(books, &n, id);
        } else if (choice == 5) {
            char id[20];
            getchar();
            printf("Nhap ma sach can cap nhat: ");
            fgets(id, sizeof(id), stdin);
            updateBookById(books, n, id);
        } else if (choice == 6) {
            int asc;
            printf("Nhap 1 de sap xep tang, 0 de sap xep giam: ");
            scanf("%d", &asc);
            sortBooksByPrice(books, n, asc);
        } else if (choice == 7) {
            char title[100];
            getchar();
            printf("Nhap ten sach can tim: ");
            fgets(title, sizeof(title), stdin);
            searchBookByTitle(books, n, title);
        } else if (choice == 8) {
            printf("Thoat chuong trinh.\n");
        } else {
            printf("Lua chon khong hop le!\n");
        }
    } while (choice != 8);

    return 0;
}
