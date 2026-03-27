#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<windows.h>

#define max_player 4
#define petak 100
#define max_ular 8
#define max_tangga 8

#define RED "\033[31m"
#define YELLOW "\033[33m"
#define GREEN "\033[32m"
#define BLUE "\033[34m"
#define RESET "\033[0m"

typedef struct{
    char nama[50];
    int pos;
    int selesai;
    int rank;
    int beruntun_6;
    int butuh_6;
    int bot;
}player;

typedef struct{
    int start;
    int end;
}perks;

perks ular[max_ular];
perks tangga[max_tangga];
int jumlah_ular=0, jumlah_tangga=0, mode;

void login(){
    char uname[50], pw[50];
    printf("--- Login ---\n");
    printf("Masukkan username: ");
    fgets(uname, sizeof(uname), stdin);
    uname[strcspn(uname, "\n")] = '\0';
    printf("Masukkan password: ");
    fgets(pw, sizeof(pw), stdin);
    pw[strcspn(pw, "\n")] = '\0';
    printf("%sLogin berhasil!\n%s", GREEN, RESET);
    printf("Selamat datang %s!\n", uname);
}

int posisi_diambil(int pos){
    for(int i=0; i<jumlah_ular; i++){
        if(ular[i].start==pos || ular[i].end==pos){
            return 1;
        }
    }
    for(int i=0; i<jumlah_tangga; i++){
        if(tangga[i].start==pos || tangga[i].end==pos){
            return 1;
        }
    }
    return 0;
}

int kocok_dadu(){
    return (rand()%6)+1;
}

void generate_perks(){
    jumlah_ular=0;
    jumlah_tangga=0;

    int target_ular=5+(rand()%(max_ular-4));
    int target_tangga=5+(rand()%(max_tangga-4));

    while(jumlah_tangga<target_tangga){
        int a=2+rand()%(petak-2);
        int b=2+rand()%(petak-2);
        if(a>=b){
            continue;
        }
        if(posisi_diambil(a) || posisi_diambil(b)){
            continue;
        }
        tangga[jumlah_tangga].start=a;
        tangga[jumlah_tangga].end=b;
        jumlah_tangga++;
    }

    while(jumlah_ular<target_ular){
        int a=2+rand()%(petak-2);
        int b=2+rand()%(petak-2);
        if(a<=b){
            continue;
        }
        if(posisi_diambil(a) || posisi_diambil(b)){
            continue;
        }
        ular[jumlah_ular].start=a;
        ular[jumlah_ular].end=b;
        jumlah_ular++;
    }
}

void sort_perks(){
    for(int i=0; i<jumlah_ular-1; i++){
        for(int j=jumlah_ular-1; j>i; j--){
            if(ular[j-1].start < ular[j].start){
                perks temp=ular[j];
                ular[j]=ular[j-1];
                ular[j-1]=temp;
            }
        }
    }
    for(int i=0; i<jumlah_tangga-1; i++){
        for(int j=jumlah_tangga-1; j>i; j--){
            if(tangga[j-1].start > tangga[j].start){
                perks temp=tangga[j];
                tangga[j]=tangga[j-1];
                tangga[j-1]=temp;
            }
        }
    }
}

void print_perks(){
    printf("\nPETA TANGGA & ULAR:\n");
    for(int i=0; i<jumlah_tangga; i++){
        printf("%sTangga: %3d => %3d %s\n", GREEN, tangga[i].start, tangga[i].end, RESET);
    }
    for(int i=0; i<jumlah_ular; i++){
        printf("%sUlar: %3d => %3d %s\n", RED, ular[i].start, ular[i].end, RESET);
    }
    printf("\n");
}

int perks_checking(int pos){
    for(int i=0; i<jumlah_tangga; i++){
        if(tangga[i].start==pos){
            return tangga[i].end;
        }
    }
    for(int i=0; i<jumlah_ular; i++){
        if(ular[i].start==pos){
            return ular[i].end;
        }
    }
    return pos;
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

void input_string(const char *prompt, char *out, int panjang, int counter){
    do{
        printf("%s %d: ", prompt, counter);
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

int bot_name(const char *nama){
    if(strcasecmp(nama, "bot")==0){
        return 1;
    }
    return 0;
}

void print_posisi(player players[], int nplayers, int loop){
    printf("Posisi pemain saat ini:\n");
    for(int i=0; i<nplayers; i++){
        printf("- %-20s: ", players[i].nama);
        if(players[i].selesai==1 && mode==3){
            printf("%sSelesai, dalam %d lemparan dadu%s", GREEN, loop, RESET);
        }else if(players[i].selesai==1){
            if(players[i].rank==nplayers){
                printf("%sLOSER!%s", RED, RESET);
            }else{
                printf("%sSelesai, peringkat %d%s", GREEN, players[i].rank, RESET);
            }
        }else if(players[i].pos==0){
            printf("%sBelum masuk papan (dapatkan 6 untuk masuk)%s", RED, RESET);
        }else{
            printf("Petak %d", players[i].pos);
        }
        printf("\n");
    }
    printf("\n");
}

void saving(player players[], int nplayers, int turn, int rank, int loop){
    FILE *f;
    f=fopen("progress.txt", "w");

    if(!f){
        printf("%sGagal menyimpan progress\n%s", RED, RESET);
        return;
    }
    fprintf(f, "%d %d %d %d %d %d %d\n", nplayers, turn, mode, jumlah_ular, jumlah_tangga, rank, loop);
    for(int i=0; i<jumlah_ular; i++){
        fprintf(f, "%d %d\n", ular[i].start, ular[i].end);
    }
    for(int i=0; i<jumlah_tangga; i++){
        fprintf(f, "%d %d\n", tangga[i].start, tangga[i].end);
    }
    for(int i=0; i<nplayers; i++){
        fprintf(f, "\"%s\" %d %d %d %d %d %d\n",
            players[i].nama,
            players[i].pos,
            players[i].selesai,
            players[i].rank,
            players[i].beruntun_6,
            players[i].butuh_6,
            players[i].bot);
    }
    fclose(f);
}

int load(player players[], int *nplayers, int *turn, int *rank, int *loop){
    FILE *f;
    f=fopen("progress.txt", "r");

    if(!f) return 0;
    if(fscanf(f, "%d %d %d %d %d %d %d", nplayers, turn, &mode, &jumlah_ular, &jumlah_tangga, rank, loop)!=7){
        fclose(f);
        return 0;
    }
    for(int i=0; i<jumlah_ular; i++){
        fscanf(f, "%d %d", &ular[i].start, &ular[i].end);
    }
    for(int i=0; i<jumlah_tangga; i++){
        fscanf(f, "%d %d", &tangga[i].start, &tangga[i].end);
    }
    for(int i=0; i<*nplayers; i++){
        fscanf(f, " \"%49[^\"]\" %d %d %d %d %d %d",
            players[i].nama,
            &players[i].pos,
            &players[i].selesai,
            &players[i].rank,
            &players[i].beruntun_6,
            &players[i].butuh_6,
            &players[i].bot);
    }
    fclose(f);
    return 1;
}

int if_tersimpan(int *tersimpan){
    if(*tersimpan==1){
        printf("%sProgress sebelumnya ditemukan!\n%s", YELLOW, RESET);
        printf("1. Lanjutkan progress\n");
        printf("2. Mulai baru\n");
        int jawab=input_range("Pilih: ", 1, 2);
        if(jawab==2){
            printf("%sMenghapus progress", RED);
            Sleep(500);
            printf(".");
            Sleep(500);
            printf(".");
            Sleep(500);
            printf(".%s\n", RESET);
            Sleep(500);
            printf("%sProgress berhasil terhapus!%s\n", GREEN, RESET);
            *tersimpan=0;
            return 0;
        }
        printf("%sMelanjutkan progress", GREEN);
        Sleep(500);
        printf(".");
        Sleep(500);
        printf(".");
        Sleep(500);
        printf(".%s\n", RESET);
        Sleep(500);
        return 1;
    }
    return 0;
}

int pilih_multiplayer(player players[]){
    int nplayers=input_range("Masukkan jumlah pemain (2-4): ", 2, max_player);
    for(int i=0; i<nplayers; i++){
        input_string("Nama pemain", players[i].nama, sizeof(players[i].nama), i+1);

        if(bot_name(players[i].nama)==1){
            players[i].bot=1;
            printf("%s[Info] Pemain %d berhasil diatur sebagai BOT!\n%s", YELLOW, i+1, RESET); 
        }else{
            players[i].bot=0;
        }

        players[i].pos=0;
        players[i].selesai=0;
        players[i].rank=0;
        players[i].butuh_6=1;
        players[i].beruntun_6=0;
    }
    return nplayers;
}

int pilih_bot(player players[]){
    int nplayers=1;
    input_string("Nama pemain", players[0].nama, sizeof(players[0].nama), 1);

    if(bot_name(players[0].nama)==1){
        players[0].bot=1;
        printf("%s[Info] Pemain berhasil diatur sebagai BOT!\n%s", YELLOW, RESET);
    }else{
        players[0].bot=0; 
    }
    players[0].pos=0;
    players[0].selesai=0;
    players[0].rank=0;
    players[0].butuh_6=1;
    players[0].beruntun_6=0;

    int nbots=input_range("Jumlah bot (1-3): ", 1, max_player-1);
    for(int i=0; i<nbots; i++){
        int index=nplayers++;

        sprintf(players[index].nama, "Bot %d", i + 1);
        players[index].bot=1;
        players[index].pos=0;
        players[index].selesai=0;
        players[index].rank=0;
        players[index].butuh_6=1;
        players[index].beruntun_6=0;
    }
    return nplayers;
}

int pilih_solo(player players[]){
    int nplayers=1;
    input_string("Nama pemain", players[0].nama, sizeof(players[0].nama), 1);

    if(bot_name(players[0].nama)==1){
        players[0].bot=1;
        printf("%s[Info] Pemain berhasil diatur sebagai BOT!\n%s", YELLOW, RESET);
    }else{
        players[0].bot=0; 
    }
    players[0].pos=0;
    players[0].selesai=0;
    players[0].rank=0;
    players[0].butuh_6=1;
    players[0].beruntun_6=0;
    return nplayers;
}

int pilih_mode(player players[]){
    mode=input_range("1 = Multiplayer\n2 = Bot\n3 = Solo race\nPilih: ", 1, 3);

    if(mode==1){
        return pilih_multiplayer(players);
    }else if(mode==2){
        return pilih_bot(players);
    }else{
        return pilih_solo(players);
    }
}

int sisa_pemain(player players[], int nplayers, int *terakhir){
    int tersisa=0;
    *terakhir=-1;
    for(int i=0; i<nplayers; i++){
        if(!players[i].selesai){
            tersisa++;
            *terakhir=i;
        }
    }
    return tersisa;
}

int sisa_1(player players[], int tersisa, int terakhir, int nplayers){
    if(tersisa==1 && mode!=3){
        players[terakhir].selesai=1;
        players[terakhir].rank=nplayers;
        printf("%s%s adalah pemain terakhir yang tersisa, maka dianggap KALAH!\n%s", RED, players[terakhir].nama, RESET);
        return 1;
    }
    return 0;
}

int cek_klik(player *p, player players[], int nplayers, int turn, int loop, int rank){
    char klik[10];

    if(p->bot){
        int dadu=kocok_dadu();
        Sleep(1200);
        printf("[BOT] %s%s melempar dadu...%s dapat %s%d%s\n", YELLOW, p->nama, RESET, GREEN, dadu, RESET);
        return dadu;
    }
    printf("Klik enter untuk lempar dadu ");
    fgets(klik, sizeof(klik), stdin);

    if(strncmp(klik, "-99", 3)==0){
        printf("%sKeluar dari permainan, menyimpan progress", GREEN);
        Sleep(500);
        printf(".");
        Sleep(500);
        printf(".");
        Sleep(500);
        printf(".%s\r\n", RESET);
        Sleep(500);
        saving(players, nplayers, turn, rank, loop);
        printf("%sProgress berhasil tersimpan!\r\n%s", GREEN, RESET);
        return -99;
    }else if(klik[0]=='1'){
        print_posisi(players, nplayers, loop);
        return -1;
    }else if(klik[0]=='2'){
        print_perks();
        return -1;
    }

    int dadu=kocok_dadu();
    printf("%s%s melempar dadu...%s dapat %s%d%s\n", YELLOW, p->nama, RESET, GREEN, dadu, RESET);
    return dadu;
}

int cek_streak_6(player *p, int dadu, int *giliran_lagi){
    if(p->beruntun_6>=2 && dadu==6){
        printf("%s%s mendapatkan 3x6 berturut-turut, 6 dibatalkan!%s\n", RED, p->nama, RESET);
        *giliran_lagi=0;
        p->beruntun_6=0;
        return 1;
    }
    return 0;
}

int belum_masuk(player *p, int dadu){
    if(dadu!=6){
        printf("%s%s belum masuk papan! Dapatkan 6!%s\n", RED, p->nama, RESET);
        return 0;
    }
    p->pos=1;
    p->butuh_6=0;
    printf("%s masuk kepapan, dan berada dipetak %d\n", p->nama, p->pos);
    if(mode!=3){
        printf("%sDapat 6! Giliran tambahan\n%s", BLUE, RESET);
        p->beruntun_6++;
        return 1;
    }
    return 0;
}

int gerak_player(player *p, int dadu){
    int target=p->pos+dadu;

    if(target>petak){
        int mundur=target-petak;
        p->pos=petak-mundur;
        printf("%s sekarang berada di petak %d\n", p->nama, target);
        printf("%s%s melewati 100, mundur ke petak %d%s\n", RED, p->nama, p->pos, RESET);
    }else{
        p->pos=target;
    }
    int pindah_pos=perks_checking(p->pos);
 
    if(pindah_pos!=p->pos){
        if(pindah_pos>p->pos){
            printf("%s%s naik tangga! %d => %d%s\n", GREEN, p->nama, p->pos, pindah_pos, RESET);
        }else{
            printf("%s%s kena ular! %d => %d%s\n", RED, p->nama, p->pos, pindah_pos, RESET);
        }
        p->pos=pindah_pos;
    }else{
        printf("%s sekarang berada di petak %d\n", p->nama, p->pos);
        return 1;
    }
    return 0;
}

int menang(player *p, int *hitung_rank){
    if(p->pos==petak){
        p->selesai=1;
        if(mode!=3){
            p->rank=(*hitung_rank)++;
            printf("%sTelah menang! Peringkat: %d\n%s", GREEN, p->rank, RESET);
        }else{
            printf("%sSelesai!%s\n", GREEN, RESET);
        }
        return 1;
    }
    return 0;
}

int cek_6(player *p, int dadu, int *giliran_lagi){
    if(dadu==6 && mode!=3){
        printf("%sDapat 6! Giliran tambahan\n%s", BLUE, RESET);
        *giliran_lagi=1;
        p->beruntun_6++;
        return 1;
    }
    return 0;
}

int looping_game(player players[], int nplayers, int turn, int hitung_rank, int loop_counting){
    int jumlah_menang=0;

    while(jumlah_menang<nplayers){
        int tersisa, terakhir, dadu, giliran_lagi=1;
        tersisa=sisa_pemain(players, nplayers, &terakhir);

        if(sisa_1(players, tersisa, terakhir, nplayers)==1) break;
        
        player *p=&players[turn];
        if(p->selesai){
            turn=(turn+1)%nplayers;
            continue;
        }

        printf("%s-- Giliran %s --%s\n", BLUE, p->nama, RESET);

        while(giliran_lagi && !p->selesai){
            giliran_lagi=0;
            dadu=cek_klik(p, players, nplayers, turn, loop_counting, hitung_rank);
            if(dadu==-99) return 1;
            if(dadu==-1) continue;

            if(cek_streak_6(p, dadu, &giliran_lagi)==1) break;

            if(p->butuh_6 && p->pos==0){
                if(belum_masuk(p, dadu)==1){
                    giliran_lagi=1;
                }
            }else{
                if(gerak_player(p, dadu)==1){
                    if(menang(p, &hitung_rank)==1){
                        jumlah_menang++;
                        break;
                    }
                }

                if(cek_6(p, dadu, &giliran_lagi)!=1){
                    p->beruntun_6=0;
                }
            }
            saving(players, nplayers, turn, hitung_rank, loop_counting);
        }

        if(dadu!=-1){
            turn=(turn+1)%nplayers;
        }
        if(mode==3 && dadu!=-1){
            loop_counting++;
        }
    }
    printf("\n=== PAPAN PERINGKAT ===\n");
    print_posisi(players, nplayers, loop_counting);
    remove("progress.txt");
    return 0;
}

int main(){
    srand((unsigned int)time(NULL));

    player players[max_player];
    int nplayers=0, turn=0, hitung_rank=1, loop=0, tersimpan=load(players, &nplayers, &turn, &hitung_rank, &loop), lagi;


    printf("=== Game ular tangga ===\n");
    if(tersimpan == 0){
        login();
    }else if(if_tersimpan(&tersimpan)==0){
        remove("progress.txt");
    }

    do{
        if(tersimpan==0){
            nplayers=pilih_mode(players);
            generate_perks();
            sort_perks();
            print_perks();
            printf("%sDaftar command: %s\n", YELLOW, RESET);
            printf("1. (-99): Keluar dari game, dan autosave progress permainan\n");
            printf("2. (1): Tampilkan posisi seluruh pemain\n");
            printf("3. (2): Tampilkan posisi seluruh ular dan tangga\n\n");
        }
        int jalan=looping_game(players, nplayers, turn, hitung_rank, loop);
        
        if(jalan==1){
            break;
        }else{
            remove("progress.txt");
            turn=0;
            tersimpan=0;
            hitung_rank=1;
            printf("1. Iya \n");
            printf("2. Tidak \n");
            lagi=input_range("Main lagi? ", 1, 2);
        }
    }while(lagi==1);
    printf("%sTerima kasih telah bermain!%s", BLUE, RESET);
}