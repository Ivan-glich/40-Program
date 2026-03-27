#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[100];
    int qty;
} Item;

void chomp(char *s) {
    size_t len = strlen(s);
    if (len == 0) return;
    if (s[len-1] == '\n') s[len-1] = '\0';
}

int add_item(const Item *it) {
    FILE *fp = fopen("shopping_list.txt", "a");
    if (!fp) {
        perror("Gagal membuka file untuk menambah item");
        return 0;
    }
    fprintf(fp, "%s|%d\n", it->name, it->qty);
    fclose(fp);
    return 1;
}

void show_list() {
    FILE *fp = fopen("shopping_list.txt", "r");
    char line[200];

    if (!fp) {
        printf("Belum ada shopping list (file '%s' tidak ditemukan).\n", "shopping_list.txt");
        return;
    }

    printf("\n=== Shopping List ===\n");
    int idx = 1;
    while (fgets(line, sizeof(line), fp)) {
        char name[100];
        int qty;
        if (sscanf(line, "%99[^|]|%d", name, &qty) == 2) {
            printf("%d. %s (jumlah: %d)\n", idx++, name, qty);
        } else {
            chomp(line);
            if (strlen(line) > 0) {
                printf("%d. [baris rusak] %s\n", idx++, line);
            }
        }
    }

    if (idx == 1) {
        printf("Shopping list kosong.\n");
    }
    printf("=====================\n\n");

    fclose(fp);
}

int main() {
    char input[200];
    while (1) {
        printf("==== MENU ====\n");
        printf("1. Tambah item\n");
        printf("2. Tampilkan shopping list\n");
        printf("3. Keluar\n");
        printf("Pilih (1-3): ");

        if (!fgets(input, sizeof(input), stdin)) {
            printf("\nInput error. Keluar.\n");
            break;
        }
        chomp(input);
        if (strcmp(input, "1") == 0) {
            Item it;
            printf("Nama item: ");
            if (!fgets(it.name, sizeof(it.name), stdin)) {
                printf("Gagal membaca nama.\n");
                continue;
            }
            chomp(it.name);

            if (strlen(it.name) == 0) {
                printf("Nama tidak boleh kosong.\n");
                continue;
            }

            printf("Jumlah: ");
            if (!fgets(input, sizeof(input), stdin)) {
                printf("Gagal membaca jumlah.\n");
                continue;
            }
            chomp(input);

            char *endptr;
            long val = strtol(input, &endptr, 10);
            if (endptr == input || *endptr != '\0') {
                printf("Jumlah tidak valid. Masukkan angka bulat.\n");
                continue;
            }
            if (val < 0) {
                printf("Jumlah tidak boleh negatif.\n");
                continue;
            }
            it.qty = (int)val;

            if (add_item(&it)) {
                printf("Item \"%s\" (x%d) berhasil ditambahkan.\n", it.name, it.qty);
            } else {
                printf("Gagal menambahkan item.\n");
            }

        } else if (strcmp(input, "2") == 0) {
            show_list();
        } else if (strcmp(input, "3") == 0) {
            printf("Terima kasih!\n");
            break;
        } else {
            printf("Pilihan tidak valid. Silakan pilih 1, 2, atau 3.\n");
        }
    }
}