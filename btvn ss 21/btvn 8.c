#include <stdio.h>
#include <string.h>

#define MAX 100

struct Product {
    char id[20];       
    char name[50];    
    float importPrice; 
    float sellPrice;  
    int quantity;   
};

void displayProducts(struct Product products[], int n) {
    printf("\n--- Danh sach san pham ---\n");
    for (int i = 0; i < n; i++) {
        printf("San pham %d:\n", i + 1);
        printf("Ma: %s\n", products[i].id);
        printf("Ten: %s\n", products[i].name);
        printf("Gia nhap: %.2f\n", products[i].importPrice);
        printf("Gia ban: %.2f\n", products[i].sellPrice);
        printf("So luong: %d\n", products[i].quantity);
        printf("-----------------------------\n");
    }
}

void addProduct(struct Product products[], int *n, struct Product newProduct, float *revenue) {
    for (int i = 0; i < *n; i++) {
        if (strcmp(products[i].id, newProduct.id) == 0) {
            products[i].quantity += newProduct.quantity;
            *revenue -= newProduct.importPrice * newProduct.quantity;
            printf("San pham da ton tai, da tang so luong!\n");
            return;
        }
    }
    products[*n] = newProduct;
    (*n)++;
    *revenue -= newProduct.importPrice * newProduct.quantity;
}

void updateProduct(struct Product products[], int n, char id[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(products[i].id, id) == 0) {
            printf("Nhap ten moi: ");
            getchar();
            fgets(products[i].name, sizeof(products[i].name), stdin);
            printf("Nhap gia nhap moi: ");
            scanf("%f", &products[i].importPrice);
            printf("Nhap gia ban moi: ");
            scanf("%f", &products[i].sellPrice);
            printf("Nhap so luong moi: ");
            scanf("%d", &products[i].quantity);
            printf("Da cap nhat thong tin!\n");
            return;
        }
    }
    printf("Khong tim thay san pham co ma %s\n", id);
}

void sortProducts(struct Product products[], int n, int ascending) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((ascending && products[i].sellPrice > products[j].sellPrice) ||
                (!ascending && products[i].sellPrice < products[j].sellPrice)) {
                struct Product temp = products[i];
                products[i] = products[j];
                products[j] = temp;
            }
        }
    }
    printf("Da sap xep san pham theo gia %s!\n", ascending ? "tang dan" : "giam dan");
}

void searchProduct(struct Product products[], int n, char name[]) {
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strstr(products[i].name, name) != NULL) {
            printf("\nTim thay san pham:\n");
            printf("Ma: %s\n", products[i].id);
            printf("Ten: %s\n", products[i].name);
            printf("Gia nhap: %.2f\n", products[i].importPrice);
            printf("Gia ban: %.2f\n", products[i].sellPrice);
            printf("So luong: %d\n", products[i].quantity);
            found = 1;
        }
    }
    if (!found) printf("Khong tim thay san pham co ten chua '%s'\n", name);
}

void sellProduct(struct Product products[], int n, char id[], int sellQuantity, float *revenue) {
    for (int i = 0; i < n; i++) {
        if (strcmp(products[i].id, id) == 0) {
            if (products[i].quantity == 0) {
                printf("Het hang!\n");
                return;
            }
            if (sellQuantity > products[i].quantity) {
                printf("Khong con du hang!\n");
                return;
            }
            products[i].quantity -= sellQuantity;
            *revenue += sellQuantity * products[i].sellPrice;
            printf("Ban thanh cong %d san pham!\n", sellQuantity);
            return;
        }
    }
    printf("Khong tim thay san pham co ma %s\n", id);
}

int main() {
    struct Product products[MAX];
    int n = 0;
    float revenue = 0;
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Nhap so luong va thong tin san pham\n");
        printf("2. Hien thi danh sach san pham\n");
        printf("3. Nhap san pham\n");
        printf("4. Cap nhat thong tin san pham\n");
        printf("5. Sap xep san pham theo gia (tang/giam)\n");
        printf("6. Tim kiem san pham\n");
        printf("7. Ban san pham\n");
        printf("8. Doanh thu hien tai\n");
        printf("9. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Nhap so luong san pham: ");
            scanf("%d", &n);
            getchar();
            for (int i = 0; i < n; i++) {
                printf("Nhap thong tin san pham thu %d:\n", i + 1);
                printf("Ma: ");
                fgets(products[i].id, sizeof(products[i].id), stdin);
                printf("Ten: ");
                fgets(products[i].name, sizeof(products[i].name), stdin);
                printf("Gia nhap: ");
                scanf("%f", &products[i].importPrice);
                printf("Gia ban: ");
                scanf("%f", &products[i].sellPrice);
                printf("So luong: ");
                scanf("%d", &products[i].quantity);
                revenue -= products[i].importPrice * products[i].quantity;
                getchar();
            }
        } else if (choice == 2) {
            displayProducts(products, n);
        } else if (choice == 3) {
            struct Product newProduct;
            getchar();
            printf("Nhap ma: ");
            fgets(newProduct.id, sizeof(newProduct.id), stdin);
            printf("Nhap ten: ");
            fgets(newProduct.name, sizeof(newProduct.name), stdin);
            printf("Nhap gia nhap: ");
            scanf("%f", &newProduct.importPrice);
            printf("Nhap gia ban: ");
            scanf("%f", &newProduct.sellPrice);
            printf("Nhap so luong: ");
            scanf("%d", &newProduct.quantity);
            addProduct(products, &n, newProduct, &revenue);
        } else if (choice == 4) {
            char id[20];
            getchar();
            printf("Nhap ma san pham can cap nhat: ");
            fgets(id, sizeof(id), stdin);
            updateProduct(products, n, id);
        } else if (choice == 5) {
            int asc;
            printf("Nhap 1 de sap xep tang, 0 de sap xep giam: ");
            scanf("%d", &asc);
            sortProducts(products, n, asc);
        } else if (choice == 6) {
            char name[50];
            getchar();
            printf("Nhap ten san pham can tim: ");
            fgets(name, sizeof(name), stdin);
            searchProduct(products, n, name);
        } else if (choice == 7) {
            char id[20];
            int sellQuantity;
            getchar();
            printf("Nhap ma san pham can ban: ");
            fgets(id, sizeof(id), stdin);
            printf("Nhap so luong can ban: ");
            scanf("%d", &sellQuantity);
            sellProduct(products, n, id, sellQuantity, &revenue);
        } else if (choice == 8) {
            printf("Doanh thu hien tai: %.2f\n", revenue);
        } else if (choice == 9) {
            printf("Thoat chuong trinh.\n");
        } else {
            printf("Lua chon khong hop le!\n");
        }
    } while (choice != 9);

    return 0;
}
