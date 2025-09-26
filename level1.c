#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERNAME 20
#define MAX_DAYS 7
#define MAX_FLOORS 5
#define MAX_SEATS 4
#define DATA_FILE "library_data.txt"

// 座位状态
#define SEAT_EMPTY 0
#define SEAT_RESERVED 1
#define SEAT_CURRENT_USER 2

// 用户结构体
typedef struct {
    char username[MAX_USERNAME];
    int is_admin;
} User;

// 预约信息结构体
typedef struct {
    int day;
    int floor;
    int row;
    int col;
} Reservation;

// 全局变量
User current_user;
int seat_status[MAX_DAYS][MAX_FLOORS][MAX_SEATS][MAX_SEATS];
Reservation user_reservations[MAX_DAYS * MAX_FLOORS * MAX_SEATS * MAX_SEATS];
int reservation_count = 0;

// 函数声明
void initialize_data();
void save_data();
void load_data();
int login();
void query_seats(int day, int floor);
void reserve_seat(int day, int floor, int row, int col);
void show_reservations();
void clear_data();

int main() {
    initialize_data();
    load_data();

    int running = 1;
    char command[100];

    while (running) {
        printf("请输入指令（Login/Exit/Quit）：");
        scanf("%s", command);

        if (strcmp(command, "Login") == 0) {
            if (login()) {
                int inner_running = 1;
                while (inner_running) {
                    printf("请输入操作指令（查询：Monday Floor n；预约：Reserve Monday Floor n Seat m k；查看预约：Reservation；退出登录：Exit；退出程序：Quit）：");
                    char inner_command[100];
                    scanf("%s", inner_command);

                    if (strcmp(inner_command, "Exit") == 0) {
                        inner_running = 0;
                    } else if (strcmp(inner_command, "Quit") == 0) {
                        inner_running = 0;
                        running = 0;
                    } else if (strcmp(inner_command, "Monday") == 0) {
                        int floor;
                        scanf("%s %d", command, &floor);
                        if (strcmp(command, "Floor") == 0 && floor >= 1 && floor <= MAX_FLOORS) {
                            query_seats(0, floor - 1);
                        } else {
                            printf("指令错误\n");
                        }
                    } else if (strcmp(inner_command, "Reserve") == 0) {
                        int day, floor, row, col;
                        scanf("%s %d %s %d %s %d %d", command, &day, command, &floor, command, &row, &col);
                        if (strcmp(command, "Monday") == 0 && day == 0 && floor >= 1 && floor <= MAX_FLOORS && row >= 1 && row <= MAX_SEATS && col >= 1 && col <= MAX_SEATS) {
                            reserve_seat(day, floor - 1, row - 1, col - 1);
                        } else {
                            printf("指令错误\n");
                        }
                    } else if (strcmp(inner_command, "Reservation") == 0) {
                        show_reservations();
                    } else if (current_user.is_admin && strcmp(inner_command, "Clear") == 0) {
                        clear_data();
                    } else {
                        printf("指令错误\n");
                    }
                }
            }
        } else if (strcmp(command, "Exit") == 0) {
            // 退出登录，这里可以不做操作，因为登录后循环内处理退出
        } else if (strcmp(command, "Quit") == 0) {
            running = 0;
        } else {
            printf("指令错误\n");
        }
    }

    save_data();
    return 0;
}

void initialize_data() {
    memset(seat_status, SEAT_EMPTY, sizeof(seat_status));
    reservation_count = 0;
    current_user.username[0] = '\0';
    current_user.is_admin = 0;
}

void save_data() {
    FILE *file = fopen(DATA_FILE, "w");
    if (file == NULL) {
        printf("保存数据失败\n");
        return;
    }

    // 保存座位状态
    for (int d = 0; d < MAX_DAYS; d++) {
        for (int f = 0; f < MAX_FLOORS; f++) {
            for (int r = 0; r < MAX_SEATS; r++) {
                for (int c = 0; c < MAX_SEATS; c++) {
                    fprintf(file, "%d %d %d %d %d\n", d, f, r, c, seat_status[d][f][r][c]);
                }
            }
        }
    }

    // 保存预约信息
    fprintf(file, "-1 -1 -1 -1 -1\n"); // 分隔符
    for (int i = 0; i < reservation_count; i++) {
        fprintf(file, "%s %d %d %d %d\n", current_user.username, user_reservations[i].day, user_reservations[i].floor, user_reservations[i].row, user_reservations[i].col);
    }

    fclose(file);
}

void load_data() {
    FILE *file = fopen(DATA_FILE, "r");
    if (file == NULL) {
        printf("未找到数据文件，将使用初始数据\n");
        return;
    }

    int d, f, r, c, status;
    while (fscanf(file, "%d %d %d %d %d", &d, &f, &r, &c, &status) == 5) {
        if (d == -1) {
            break; // 遇到分隔符，开始读取预约信息
        }
        seat_status[d][f][r][c] = status;
    }

    // 读取预约信息（这里简化处理，实际可根据需求完善）
    char username[MAX_USERNAME];
    while (fscanf(file, "%s %d %d %d %d", username, &d, &f, &r, &c) == 5) {
        // 可以根据需要处理预约信息
    }

    fclose(file);
}

int login() {
    char username[MAX_USERNAME];
    printf("请输入用户名：");
    scanf("%s", username);

    strcpy(current_user.username, username);
    current_user.is_admin = (strcmp(username, "Admin") == 0);

    printf("登录成功\n");
    return 1;
}

void query_seats(int day, int floor) {
    printf("座位情况：\n");
    for (int r = 0; r < MAX_SEATS; r++) {
        for (int c = 0; c < MAX_SEATS; c++) {
            printf("%d", seat_status[day][floor][r][c]);
        }
        printf("\n");
    }
}

void reserve_seat(int day, int floor, int row, int col) {
    if (seat_status[day][floor][row][col] == SEAT_EMPTY) {
        seat_status[day][floor][row][col] = SEAT_CURRENT_USER;

        user_reservations[reservation_count].day = day;
        user_reservations[reservation_count].floor = floor;
        user_reservations[reservation_count].row = row;
        user_reservations[reservation_count].col = col;
        reservation_count++;

        printf("预约成功\n");
    } else {
        printf("该座位已被预约\n");
    }
}

void show_reservations() {
    if (reservation_count == 0) {
        printf("当前没有预约\n");
        return;
    }

    printf("您的预约：\n");
    for (int i = 0; i < reservation_count; i++) {
        printf("Monday Floor %d Seat %d %d\n", user_reservations[i].floor + 1, user_reservations[i].row + 1, user_reservations[i].col + 1);
    }
}

void clear_data() {
    initialize_data();
    remove(DATA_FILE);
    printf("数据已清空\n");
}