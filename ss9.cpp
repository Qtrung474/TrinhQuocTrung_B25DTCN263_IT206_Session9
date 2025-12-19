/*
Quiz Game bằng C với ứng dụng AI (prompt log comment ở cuối)
Yêu cầu: C chuẩn, không phụ thuộc thư viện ngoài stdio, stdlib, string, time
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stddef.h>
#ifdef _WIN32
#include <windows.h>
#endif

// Định nghĩa Struct cho một câu hỏi trắc nghiệm
typedef struct {
    char question[256];
    char options[4][128]; // 4 lựa chọn A,B,C,D
    char correct; // 'A', 'B', 'C', hoặc 'D'
} Question;

typedef struct {
    char name[64];
    int score;
} Player;

// Hàm hiển thị một câu hỏi
void printQuestion(const Question *q, int idx) {
    printf("\nQuestion %d: %s\n", idx + 1, q->question);
    printf("A. %s\n", q->options[0]);
    printf("B. %s\n", q->options[1]);
    printf("C. %s\n", q->options[2]);
    printf("D. %s\n", q->options[3]);
}

// Hoán đổi hai số nguyên (cho thuật toán shuffle)
void swapInt(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}
// Hoán đổi hai chuỗi
void swapString(char a[128], char b[128]) {
    char temp[128];
    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}

// Fisher-Yates shuffle một mảng số nguyên
void shuffle(int *arr, int n) {
    for (int i = n-1; i > 0; --i) {
        int j = rand() % (i+1);
        swapInt(&arr[i], &arr[j]);
    }
}

// Shuffle các đáp án và cập nhật đáp án đúng
void shuffleOptions(Question *q) {
    // Tạo mảng ánh xạ vị trí ban đầu
    int pos[4] = {0, 1, 2, 3};
    // Shuffle mảng vị trí
    for (int i = 3; i > 0; --i) {
        int j = rand() % (i+1);
        swapInt(&pos[i], &pos[j]);
    }
    
    // Tìm vị trí ban đầu của đáp án đúng
    int correctIdx = q->correct - 'A';
    
    // Shuffle các options theo mảng pos
    char tempOptions[4][128];
    for (int i = 0; i < 4; i++) {
        strcpy(tempOptions[i], q->options[pos[i]]);
    }
    for (int i = 0; i < 4; i++) {
        strcpy(q->options[i], tempOptions[i]);
    }
    
    // Tìm vị trí mới của đáp án đúng
    for (int i = 0; i < 4; i++) {
        if (pos[i] == correctIdx) {
            q->correct = 'A' + i;
            break;
        }
    }
}

// Đọc bảng xếp hạng từ file, trả về số lượng record đã đọc.
// playerArr phải đủ lớn cho tối đa 100 bản ghi.
int readLeaderboard(const char *fname, Player playerArr[], int maxPlayer) {
    FILE *fin = fopen(fname, "r");
    if (!fin) return 0;
    int n = 0;
    while(fscanf(fin, "%63s %d", playerArr[n].name, &playerArr[n].score) == 2 && n < maxPlayer) {
        n++;
    }
    fclose(fin);
    return n;
}

// Thêm người chơi mới vào bảng xếp hạng và ghi lại file
void writeLeaderboard(const char *fname, Player newPlayer) {
    FILE *fout = fopen(fname, "a");
    if (fout) {
        fprintf(fout, "%s %d\n", newPlayer.name, newPlayer.score);
        fclose(fout);
    }
}

// In bảng xếp hạng (danh sách con trỏ, sắp xếp giảm dần theo điểm)
void printLeaderboard(const char *fname) {
    Player players[100];
    int n = readLeaderboard(fname, players, 100);
    // Sắp xếp theo điểm giảm dần
    for (int i = 0; i < n-1; ++i) {
        for (int j = i+1; j < n; ++j) {
            if (players[j].score > players[i].score) {
                Player tmp = players[i];
                players[i] = players[j];
                players[j] = tmp;
            }
        }
    }
    printf("\n========== Leaderboard ==========\n");
    printf("%-20s | %-4s\n", "Name", "Score");
    printf("------------------------------\n");
    for (int i = 0; i < n; ++i) {
        printf("%-20s | %-4d\n", players[i].name, players[i].score);
    }
    printf("=================================\n");
}

// MAIN GAME FUNCTION
int main() {
    // Thiết lập UTF-8 cho console Windows
    #ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    #endif
    
    // 1. Tạo ngân hàng câu hỏi
    Question questions[10] = {
        {"Thủ đô của Việt Nam là gì?", {"Hà Nội", "TP.HCM", "Đà Nẵng", "Huế"}, 'A'},
        {"Ai là nhà sáng lập Microsoft?", {"Bill Gates", "Steve Jobs", "Mark Zuckerberg", "Elon Musk"}, 'A'},
        {"Hàm nào trong C để lấy input từ bàn phím?", {"scanf", "printf", "fopen", "fprintf"}, 'A'},
        {"Số pi xấp xỉ là bao nhiêu?", {"3.14", "1.41", "2.72", "1.62"}, 'A'},
        {"Ngôn ngữ lập trình nào phổ biến nhất năm 2024?", {"C", "Python", "Java", "Pascal"}, 'B'},
        {"HTML viết tắt của:", {"HyperText Markup Language", "HotMail", "How To Make Love", "HighText Machine Language"}, 'A'},
        {"Tổng các số từ 1 đến 100 là:", {"5050", "100", "5000", "505"}, 'A'},
        {"Tác giả Truyện Kiều là ai?", {"Nguyễn Du", "Nam Cao", "Xuân Diệu", "Hồ Xuân Hương"}, 'A'},
        {"2^10 bằng:", {"1024", "1000", "512", "2048"}, 'A'},
        {"Tập đoàn Apple có trụ sở chính tại đâu?", {"Cupertino", "New York", "London", "Paris"}, 'A'}
    };

    srand((unsigned int)time(NULL));

    // 2. Nhập tên người chơi
    char playerName[64];
    printf("Nhap ten nguoi choi: ");
    fgets(playerName, sizeof(playerName), stdin);
    // Xoá ký tự newline cuối tên
    size_t len = strlen(playerName);
    if (len > 0 && playerName[len-1] == '\n') playerName[len-1] = '\0';
    if (strlen(playerName) == 0) strcpy(playerName, "NoName");

    // 3. Random chỉ số 5 câu hỏi trong tổng số 10
    int idx[10] = {0,1,2,3,4,5,6,7,8,9};
    shuffle(idx, 10);

    int score = 0;

    printf("\n==== Quiz Bat Dau ====\n");
    for (int i = 0; i < 5; ++i) {
        int qidx = idx[i];
        // Shuffle các đáp án ngẫu nhiên
        shuffleOptions(&questions[qidx]);
        printQuestion(&questions[qidx], i);
        printf("Nhap dap an (A/B/C/D): ");
        char ansline[16];
        fgets(ansline, sizeof(ansline), stdin);
        char ans = 0;
        // Lấy ký tự đầu (bỏ qua các ký tự khác)
        for (int k=0; ansline[k]; ++k) {
            if (ansline[k] >= 'A' && ansline[k] <= 'D') { ans = ansline[k]; break; }
            if (ansline[k] >= 'a' && ansline[k] <= 'd') { ans = ansline[k] - 32; break; } // a->A, ...
        }
        if (ans == questions[qidx].correct) {
            printf("Dung!\n");
            score += 1;
        } else {
            printf("Sai. Dap an dung la: %c\n", questions[qidx].correct);
        }
    }

    printf("\n%s duoc %d diem tren 5.\n", playerName, score);

    // 4. Lưu kết quả vào file xếp hạng
    Player newPlayer;
    strcpy(newPlayer.name, playerName);
    newPlayer.score = score;
    writeLeaderboard("quiz_leaderboard.txt", newPlayer);

    // 5. Hiển thị bảng xếp hạng
    printLeaderboard("quiz_leaderboard.txt");

    // --- PROMPT LOG (AI prompt history) ---
    /*
    - Prompt cơ bản: "Viết code trò chơi quiz game bằng C"
    - Prompt nâng cao: "Thêm chức năng random câu hỏi, lưu điểm vào file, bảng xếp hạng, nhập tên"
    - Prompt: "Giải thích hàm rand(), Fisher-Yates shuffle, struct, fopen", ghi chú thích code
    - Prompt: "Fix lỗi gets, chuyển sang fgets, xoá ký tự xuống dòng"
    - Prompt: "Tối ưu code tách hàm: printQuestion, shuffle, leaderboard"
    - Prompt: "Đánh giá: Ưu điểm dùng AI: nhanh sáng tạo, học hỏi nhanh. Nhược: phải kiểm tra kỹ lỗi, code đôi khi dư thừa, đôi khi AI tự sinh tên biến hoặc flow chưa phù hợp nhu cầu"
    */
    // --- END PROMPT LOG ---

    // Nhận xét cá nhân: Sử dụng AI giúp tăng tốc xây dựng ý tưởng, nhưng kết quả cần kiểm tra lại logic và bảo mật (file xử lý đơn giản, lỗi nhập liệu cần kiểm soát kỹ hơn).
    return 0;
}
