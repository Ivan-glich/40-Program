#include<stdio.h>
#include<string.h>
#include<time.h>
#include<ctype.h>

#define bar 15
#define kol 6

#define RED "\033[31m"
#define YELLOW "\033[33m"
#define GREEN "\033[32m"
#define BLUE "\033[34m"
#define RESET "\033[0m"

typedef struct{
    char nama[100];
    int count;
    char kode_kursi[90][10];
    char kode_bagasi[90];
    char kelas[16];
    int harga[90];
    int total;
    time_t timestamp;
}booking;

char seats[bar][kol];
int first, business, economy;
int bag_a, bag_b, bag_c;

void save_seats(){
    FILE *f=fopen("Seat.txt", "w");
    if(!f){
        printf("%sGagal menyimpan file!%s", RED, RESET);
        return;
    }
    for(int i=0; i<bar; i++){
        for(int j=0; j<kol; j++){
            fputc(seats[i][j], f);
            if(j<kol-1) fputc(' ', f);
        }
        fputc('\n', f);
    }
    fclose(f);
}

void reset_seats(){
    for(int i=0; i<bar; i++){
        for(int j=0; j<kol; j++){
            seats[i][j]='-';
        }
    }
}

void cek_file(){
    FILE *f;
    f=fopen("Harga.txt", "r");
    if(!f){
        f=fopen("Harga.txt", "w");
        if(f){
            fprintf(f,"first 1500000\nbusiness 1000000\neconomy 600000");
            fclose(f);
        }
    }
    fclose(f);

    f=fopen("Bagasi.txt", "r");
    if(!f){
        f=fopen("Bagasi.txt", "w");
        if(f){
            fprintf(f, "A 100000\nB 175000\nC 300000\n");
            fclose(f);
        }
    }
    fclose(f);

    f=fopen("Seat.txt", "r");
    if(!f){
        reset_seats();
        save_seats();
    }
    fclose(f);
}

void load_harga(){
    FILE *f=fopen("Harga.txt", "r");
    if(f){
        char label[32];
        int x;
        while(fscanf(f, "%s %d", label, &x)==2){
            if(strcasecmp(label, "first")==0){
                first=x;
            }else if(strcasecmp(label, "business")==0){
                business=x;
            }else if(strcasecmp(label, "economy")==0){
                economy=x;
            }
        }
        fclose(f);
    }
    f=fopen("Bagasi.txt", "r");
    if(f){
        char code;
        int x;
        while(fscanf(f, " %c %d", &code, &x)==2){
            if(code=='A'){
                bag_a=x;
            }else if(code=='B'){
                bag_b=x;
            }else if(code=='C'){
                bag_c=x;
            }
        }
        fclose(f);
    }
}

void load_seats(){
    FILE *f=fopen("Seat.txt", "r");
    if(!f){
        reset_seats();
        return;
    }
    for(int i=0; i<bar; i++){
        for(int j=0; j<kol; j++){
            int ch=fgetc(f);

            while(ch!=EOF && (ch == ' ' || ch == '\n' || ch == '\r')){
                ch=fgetc(f);
            }
            if(ch==EOF){
                seats[i][j]='-';
            }else{
                seats[i][j]=(char)ch;
            }
        }

        int ch2=fgetc(f);
        while(ch2!=EOF && ch2!='\n'){
            ch2=fgetc(f);
        }
    }
    fclose(f);
}

void display_seats(){
    printf("%s   A B C D E F%s\n", BLUE, RESET);
    for(int i=0; i<bar; i++){
        printf("%s%2d %s", BLUE, i+1, RESET);
        for(int j=0; j<kol; j++){
            printf("%c ", seats[i][j]);
        }
        printf("\n");
    }
}

int indexer(char huruf){
    huruf=toupper(huruf);
    return huruf-'A';
}

int kelompok_kelas(const char *kelas, int row){
    if(row<1 || row>bar){
        return 0;
    }
    if(strcasecmp(kelas, "first")==0 || strcasecmp(kelas, "utama")==0){
        return row>=1 && row<=2;
    }else if(strcasecmp(kelas, "business")==0 || strcasecmp(kelas, "bisnis")==0){
        return row>=3 && row<=5;
    }else if(strcasecmp(kelas, "economy")==0 || strcasecmp(kelas, "ekonomi")==0){
        return row>=6 && row <=15;
    }
    return 0;
}

int kosong(const char kelas[]){
    int hitung=0;
    for(int i=0; i<bar; i++){
        if(kelompok_kelas(kelas, i+1)){
            for(int j=0; j<kol; j++){
                if(seats[i][j]=='-'){
                    hitung++;
                }
            }
        }
    }
    return hitung;
}

int harga_per_kelas(const char kelas[]){
    if(strcasecmp(kelas, "first")==0 || strcasecmp(kelas, "utama")==0){
        return first;
    }else if(strcasecmp(kelas, "business")==0 || strcasecmp(kelas, "bisnis")==0){
        return business;
    }else{
        return economy;
    }
}

void clear_input(){
    int c;
    while((c=getchar())!='\n' && c!=EOF);
}

int input_range(const char *prompt, int min, int max){
    int x;
    while(1>0){
        printf("%s", prompt);
        if(scanf("%d", &x)!=1){
            printf("%sInput tidak valid!%s\n", RED, RESET);
            clear_input();
            continue;
        }
        clear_input();
        if(x<min || x>max){
            printf("%sMasukkan antara %d sampai %d!\n%s", RED, min, max, RESET);
            continue;
        }
        return x;
    }
}

char input_char(const char *prompt){
    char cek[100], c ='\0';
    do{
        printf("%s", prompt);
        fgets(cek, sizeof(cek), stdin);

        size_t pnjg=strlen(cek);
        if(pnjg>0 && cek[pnjg-1]=='\n'){
            cek[pnjg-1]='\0';
        }
        if(cek[0]=='\0'){
            printf("%sInput tidak bisa kosong!%s\n", RED, RESET);
            continue;
        }
        if(cek[1]!='\0'){
            printf("%sMasukkan 1 huruf saja!%s\n", RED, RESET);
            continue;
        }
        c=cek[0];
    }while(c=='\0');
    return c;
}

char input_char2(const char *prompt){
    char cek[100], c = '\0';
    while(1>0){
        printf("%s", prompt);
        fgets(cek, sizeof(cek), stdin);

        size_t len = strlen(cek);
        if (len > 0 && cek[len-1] == '\n'){
            cek[len-1] = '\0';
            len--;
        }
        if (len == 0){
            return 'X';
        }
        if (len > 1){
            printf("%sMasukkan 1 huruf saja!%s\n", RED, RESET);
            continue;
        }
        return cek[0];
    }
}

void input_string(const char *prompt, char *out, int panjang){
    do{
        printf("%s", prompt);
        fgets(out, panjang, stdin);

        size_t pnjg=strlen(out);
        if(pnjg>0 && out[pnjg-1]=='\n'){
            out[pnjg-1]='\0';
        }
        
        if(out[0]=='\0'){
            printf("%sInput tidak bisa kosong!\n%s", RED, RESET);
        }
    }while(out[0]=='\0');
}

void menu_info(){
    int kolom;
    printf("%s=== Info Kursi ===%s\n", BLUE, RESET);
    display_seats();
    int baris=input_range("Masukkan nomor baris (1-15): ", 1, 15);
    while(1>0){
        kolom=input_char("Masukkan huruf kursi (A-F): ");
        kolom=toupper((unsigned char)kolom);
        if(kolom<'A' || kolom>'F'){
            printf("%sKursi tidak valid!%s\n", RED, RESET);
            continue;
        }
        break;
    }
    int idx=indexer(kolom);
    char s=seats[baris-1][idx];
    if(s=='-'){
        printf("%sKursi %d%c masih kosong%s\n", GREEN, baris, kolom, RESET);
    }else if(s=='X'){
        printf("%sKursi %d%c sudah dipesan%s\n", RED, baris, kolom, RESET);
    }else{
        printf("%sKursi %d%c sudah dipesan (bagasi: %c)%s\n", RED, baris, kolom, s, RESET);
    }
}

void print_receipt(const booking *b){
    struct tm tm=*localtime(&b->timestamp);
    printf("\n%s===== Struk Pesanan =====%s\n", BLUE, RESET);
    char nama_upper[16];
    strcpy(nama_upper, b->nama);
    nama_upper[sizeof(nama_upper)-1]='\0';
    for (int i=0; nama_upper[i]!='\0'; i++) {
        nama_upper[i]=toupper((unsigned char)nama_upper[i]);
    }
    printf("Nama            : %s\n", nama_upper);
    printf("Jumlah pesanan  : %d\n", b->count);
    char kelas_upper[16];
    strcpy(kelas_upper, b->kelas);
    kelas_upper[sizeof(kelas_upper)-1] = '\0';
    for (int i=0; kelas_upper[i]!='\0'; i++) {
        kelas_upper[i]=toupper((unsigned char)kelas_upper[i]);
    }
    printf("Kelas           : %s\n", kelas_upper);
    printf("Kode kursi      : ");
    for(int i=0; i<b->count; i++){
        printf("%s%s", b->kode_kursi[i], (i==b->count-1) ? "" : ", ");
    }
    printf("\nTambahan Bagasi : ");
    for(int i=0; i<b->count; i++){
        if(b->kode_bagasi[i]=='X'){
            printf("None");
        }else{
            printf("%c", b->kode_bagasi[i]);
        }
        if(i<b->count-1){
            printf(", ");
        }
    }
    printf("\nHarga per kursi : %d\n", harga_per_kelas(b->kelas));
    printf("\nWaktu Pemesanan: %02d-%02d-%04d %02d:%02d:%02d\n", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900, tm.tm_hour, tm.tm_min, tm.tm_sec);
    printf("Total bayar     : %d\n", b->total);
    printf("Terima kasih telah memesan tiket penerbangan UNTAR AIR!\n");
    printf("=========================\n");
}

void menu_statistics(){
    int jumlah=bar*kol, unfilled=0, filled=0;
    int kosong_first=0, total_first=0, kosong_business=0, total_business=0, kosong_economy=0, total_economy=0;
    long pendapatan=0L;

    for(int i=0; i<bar; i++){
        int baris=i+1;
        for(int j=0; j<kol; j++){
            char s=seats[i][j];
            if(s=='-'){
                unfilled++;
            }else{
                filled++;
                int harga_flat, harga_bag;
                if(kelompok_kelas("first", baris)) harga_flat=first;
                else if(kelompok_kelas("business", baris)) harga_flat=business;
                else harga_flat=economy;

                if(s=='A') harga_bag=bag_a;
                else if(s=='B') harga_bag=bag_b;
                else if(s=='C') harga_bag=bag_c;
                else harga_bag=0;

                pendapatan+=harga_flat+harga_bag;
            }
            if(kelompok_kelas("first", baris)){
                total_first++;
                if(seats[i][j]=='-'){
                    kosong_first++;
                }
            }else if(kelompok_kelas("business", baris)){
                total_business++;
                if(seats[i][j]=='-'){
                    kosong_business++;
                }
            }else{
                total_economy++;
                if(seats[i][j]=='-'){
                    kosong_economy++;
                }
            }
        }
    }
    printf("%s--- Statistics Kursi ---%s\n", BLUE, RESET);
    printf("Jumlah kursi total: %d\n", jumlah);
    printf("Kursi kosong: %d\n", unfilled);
    printf("Kursi terisi: %d\n", filled);
    printf("Persentase keterisian per kelas:\n");
    printf(" - First class: %.2f%% (%d/%d)\n", 100.0*(total_first-kosong_first)/total_first, (total_first-kosong_first), total_first);
    printf(" - Business class: %.2f%% (%d/%d)\n", 100.0*(total_business-kosong_business)/total_business, (total_business-kosong_business), total_business);
    printf(" - Economy class: %.2f%% (%d/%d)\n", 100.0*(total_economy-kosong_economy)/total_economy, (total_economy-kosong_economy), total_economy);
    printf("Total pendapatan: %ld\n", pendapatan);
}

void menu_pesan(){
    int tersedia=0, hargabag;
    booking b;
    memset(&b, 0, sizeof(b));

    printf("%s=== Pemesanan Kursi ===%s\n", BLUE, RESET);
    input_string("Nama pemesan: ", b.nama, sizeof(b.nama));
    int valid;
    do{
        valid=1;
        printf("Kelas tersedia:\n- First (baris 1-2) - (Rp %d)\n- Business (baris 3-5) - (Rp %d)\n- Economy (baris 6-15) - (Rp %d)\n", first, business, economy);
        input_string("Pilih kelas: ", b.kelas, sizeof(b.kelas));
        tersedia=kosong(b.kelas);
        if (strcasecmp(b.kelas, "first")!=0 && strcasecmp(b.kelas, "business")!=0 && strcasecmp(b.kelas, "economy")!=0
        && strcasecmp(b.kelas, "utama")!=0 && strcasecmp(b.kelas, "bisnis")!=0 && strcasecmp(b.kelas, "ekonomi")!=0){
            printf("%sKelas %s tidak tersedia!\n%s", RED, b.kelas, RESET);
            valid=0;
        }else if(tersedia==0){
            printf("%sKursi di kelas %s telah penuh! Silakan pilih kelas lain!\n%s", RED, b.kelas, RESET);
            valid=0;
        }
    }while(!valid);
    do{
        b.count=input_range("Jumlah tiket: ", 0, 90);
        if(b.count>tersedia){
            printf("%sHanya tersisa %d kursi di kelas %s\n%s", RED, tersedia, b.kelas, RESET);
        }
    }while(b.count>tersedia);

    b.total=0;
    b.timestamp=time(NULL);

    for(int i=0; i<b.count; i++){
        printf("--- Tiket %d ---\n", i+1);
        int baris;
        char kolom;
        while(1>0){
            baris=input_range("Masukkan nomor baris (1-15): ", 1, 15);
            kolom=input_char("Masukkan huruf kursi (A-F): ");
            kolom=toupper((unsigned char)kolom);
            if(kolom<'A' || kolom>'F'){
                printf("%sKursi tidak valid!%s\n", RED, RESET);
                continue;
            }
            break;
        }

        int idx=indexer(kolom);
        if(!kelompok_kelas(b.kelas, baris)){
            printf("%sBaris %d tidak valid dengan kelas %s!\n%s", RED, baris, b.kelas, RESET);
            i--;
            continue;
        }
        if(seats[baris-1][idx]!='-'){
            printf("%sKursi %d%c sudah terisi!\n%s", RED, baris, kolom, RESET);
            i--;
            continue;
        }
        
        printf("Pilihan bagasi:\nA = 0-5 KG (Rp %d)\nB = 5-10 KG (Rp %d)\nC = 10-20 KG (Rp %d)\n", bag_a, bag_b, bag_c);
        int bag=input_char2("Pakai bagasi: ");
        bag=toupper((unsigned char)bag);
        if(bag!='A' && bag!='B' && bag!='C'){
            bag='X';
        }
        
        seats[baris-1][idx]=bag;
        sprintf(b.kode_kursi[i], "%d%c", baris, kolom);
        b.kode_bagasi[i]=bag;
        b.harga[i]=harga_per_kelas(b.kelas);
        if(bag=='A') hargabag=bag_a;
        else if(bag=='B') hargabag=bag_b;
        else if(bag=='C') hargabag=bag_c;
        else hargabag=0;
        b.total+=b.harga[i]+hargabag;
    }
    save_seats();
    display_seats();
    print_receipt(&b);
}

void menu_cancel(){
    int baris;
    char kolom;
    display_seats();
    printf("%s=== Batalkan Pemesanan ===%s\n", BLUE, RESET);
    baris=input_range("Masukkan nomor baris (1-15): ", 1, 15);
    while(1>0){
        kolom=input_char("Masukkan huruf kursi (A-F): ");
        kolom=toupper((unsigned char)kolom);
        if(kolom<'A' || kolom>'F'){
            printf("%sKursi tidak valid!%s\n", RED, RESET);
            continue;
        }
        break;
    }
    int idx=indexer(kolom);
    if(seats[baris-1][idx]=='-'){
        printf("%sKursi %d%c masih kosong!%s\n", RED, baris, kolom, RESET);
        return;
    }
    char yakin;
    while(1>0){
        printf("%sBatalkan pesanan kursi %d%c?%s\n", YELLOW, baris, kolom, RESET);
        yakin=input_char("Yakin (Y/N)? ");
        yakin=toupper((unsigned char)yakin);
        if(yakin!='Y' && yakin!='N'){
            printf("%sPilihan tidak valid!\n%s", RED, RESET);
            continue;
        }
        break;
    }
    if(yakin =='Y'){
        seats[baris-1][idx]='-';
        save_seats();
        printf("%sPembatalan berhasil!\n%s", GREEN, RESET);
        display_seats();
    }else{
        printf("%sPembatalan dibatalkan!\n%s", RED, RESET);
    }
}

void menu_rekomendasi(){
    char kelas[16];
    int tersedia, valid;
    printf("=== Rekomendasi Kursi Terbaik ===\n");
    do{
        valid=1;
        input_string("Kelas tersedia:\n- First (baris 1-2)\n- Business (baris 3-5)\n- Economy (baris 6-15)\nPilih kelas untuk di rekomendasikan: ", kelas, sizeof(kelas));
        tersedia=kosong(kelas);
        if (strcasecmp(kelas, "first")!=0 && strcasecmp(kelas, "business")!=0 && strcasecmp(kelas, "economy")!=0
        && strcasecmp(kelas, "utama")!=0 && strcasecmp(kelas, "bisnis")!=0 && strcasecmp(kelas, "ekonomi")!=0){
            printf("%sKelas %s tidak tersedia!\n%s", RED, kelas, RESET);
            valid=0;
        }else if(tersedia==0){
            printf("%sKursi di kelas %s telah penuh! Silakan pilih kelas lain!\n%s", RED, kelas, RESET);
            valid=0;
        }
    }while(!valid);

    for(int i=0; i<bar; i++){
        int baris=i+1;
        if(kelompok_kelas(kelas, baris)){
            for(int j=0; j<kol; j++){
                if(seats[i][j]=='-'){
                    printf("%sRekomendasi kursi kelas %s: %d%c%s\n", GREEN, kelas, baris, 'A'+j, RESET);
                    return;
                }
            }
        }
    }
    printf("%sSemua kursi penuh dikelas %s%s\n", RED, kelas, RESET);
}

void menu_reset(){
    char uname[100], pw[100];

    printf("%s=== RESET DATA ===%s\n", BLUE, RESET);
    printf("Masukkan username: ");
    fgets(uname, sizeof(uname), stdin);
    uname[strcspn(uname, "\n")]=0;
    printf("Masukkan password: ");
    fgets(pw, sizeof(pw), stdin);
    pw[strcspn(pw, "\n")]=0;
    if(strcmp(uname, "Kelompok_8")!=0 || strcmp(pw, "DAPAT_100")!=0){
        printf("%sACCESS DENIED!\n%s", RED, RESET);
        return;
    }
    long pendapatan=0l;
    for(int i=0; i<bar; i++){
        int baris=i+1;
        for(int j=0; j<kol; j++){
            char s=seats[i][j];
            if(s!='-'){
                int harga_flat, harga_bag;
                if(kelompok_kelas("first", baris)) harga_flat=first;
                else if(kelompok_kelas("business", baris)) harga_flat=business;
                else harga_flat=economy;

                if(s=='A') harga_bag=bag_a;
                else if(s=='B') harga_bag=bag_b;
                else if(s=='C') harga_bag=bag_c;
                else harga_bag=0;

                pendapatan+=harga_flat+harga_bag;
            }
        }
    }
    printf("Total pendapatan: %ld\n", pendapatan);
    reset_seats();
    save_seats();
    printf("%sReset berhasil!%s\n", GREEN, RESET);
    display_seats();
}

int main(){
    cek_file();
    load_harga();
    load_seats();
    int pilih;
    char pilih2;

    while(1>0){
        printf("\n=== PEMESANAN TIKET UNTAR AIR ===\n");
        printf("1. Cari info kursi\n");
        printf("2. Pemesanan\n");
        printf("3. Reset Data\n");
        printf("4. Keluar\n");
        pilih=input_range("Pilih: ", 1, 4);

        switch(pilih){
            case 1:
                menu_info();
                break;
            case 2:
                printf("%s=== PEMESANAN ===%s\n", BLUE, RESET);
                printf("a. Pemesanan Kursi\n");
                printf("b. Batalkan Pemesanan\n");
                printf("c. Lihat Statistik\n");
                printf("d. Rekomendasi Kursi\n");
                printf("e. Kembali\n");
                pilih2=input_char("Pilih: ");
                pilih2 = tolower((unsigned char)pilih2);
                if(pilih2<'a' || pilih2>'e'){
                    printf("%sPilihan tidak valid! Kembali ke menu utama!%s\n", RED, RESET);
                    break;
                }
                switch(pilih2){
                    case 'a':
                        menu_pesan();
                        break;
                    case 'b':
                        menu_cancel();
                        break;
                    case 'c':
                        menu_statistics();
                        break;
                    case 'd':
                        menu_rekomendasi();
                        break;
                    default:
                        printf("%sKembali ke menu utama!%s\n", YELLOW, RESET);
                        break;
                }
                break;
            case 3:
                menu_reset();
                break;
            case 4:
                printf("%sKeluar program!%s\n", GREEN, RESET);
                return 0;
        }
    }
}