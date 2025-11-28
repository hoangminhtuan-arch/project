#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX 100

struct Employee {
    char empId[20];
    char name[50];
    char position[15];
    double baseSalary;
    int workDay;
};
struct Employee employees[MAX] = {
	{"1", "nhan vien 1", "Giam doc", 2000, 15},
	{"2", "nhan vien 2", "Nhan vien", 1000, 20},
	{"3", "nhan vien 3", "Giam doc", 2000, 15},
	{"4", "nhan vien 4", "Thu Ky", 1000, 20},
	{"5", "nhan vien 5", "Giam doc", 2000, 15},
	{"6", "nhan vien 6", "Bao ve", 1000, 20},
	{"7", "nhan vien 7", "Lao cong", 2000, 15},
	{"8", "nhan vien 8", "Giam doc", 1000, 20},
	{"9", "nhan vien 9", "Giam doc", 2000, 15},
	{"10", "nhan vien 10", "Giam doc", 1000, 15},
	{"11", "nhan vien 11", "Nhan vien", 1000, 20},
	{"12", "nhan vien 12", "Giam doc", 2000, 15},
	{"13", "nhan vien 13", "Giam doc", 1000, 15},
	{"14", "nhan vien 14", "Nhan vien", 2000, 20},
	{"15", "nhan vien 15", "Nhan vien", 1000, 15},
	{"16", "nhan vien 16", "Giam doc", 3000, 20},
	{"17", "nhan vien 17", "Nhan vien", 1000, 15},
	{"18", "nhan vien 18", "Giam doc", 3000, 20},
	{"19", "nhan vien 19", "Nhan vien", 1000, 15},
	{"20", "nhan vien 20", "Giam doc", 3000, 18},
	{"21", "nhan vien 21", "Nhan vien", 1000, 15},
	{"22", "nhan vien 22", "Giam doc", 3000, 18},
	{"23", "nhan vien 23", "Truong phong", 1000, 15},
	{"24", "nhan vien 24", "Giam doc", 3000, 15},
	{"25", "nhan vien 25", "Truong phong", 1000, 18},
	{"26", "nhan vien 26", "Giam doc", 3000, 15},
	{"27", "nhan vien 27", "Truong phong", 1000, 18},
	{"28", "nhan vien 28", "Truong phong", 3000, 15},
};
int size = 28;

// Tim kiem nhan vien theo ID
int indexByEmployeeId(char editId[]) {
    for (int i = 0; i < size; i++) {
        if (strcmp(employees[i].empId, editId) == 0) {
            return i;
        }
    }
    return -1;
}

struct TimeSheet {
    char logId[20];
    char empId[20];
    char date[20];
    char status[10];
};

void printMenu();
void newEmployee();
void updateEmployee();
void fireEmployee();
void showEmployeeList();
void searchEmployee();
void sortEmployee();
void checkInEmployee();
void showTimeSheet();

void removeNewline(char *str) {
    str[strcspn(str, "\n")] = '\0';
}

void trim(char *s) {
    char *p = s;
    char *end;
    while (isspace((unsigned char)*p)) p++;
    if (p != s) memmove(s, p, strlen(p) + 1);
    end = s + strlen(s) - 1;
    while (end >= s && isspace((unsigned char)*end)) {
        *end = '\0';
        end--;
    }
}

int isEmptyOrSpace(const char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (!isspace((unsigned char)s[i])) return 0;
    }
    return 1;
}

int main() {
    int choice;
    while (1) {
        printMenu();
        printf("Nhap lua chon cua ban: ");
        if (scanf("%d", &choice) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            printf("Lua chon khong hop le. Thu lai.\n");
            continue;
        }
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}

        switch (choice) {
            case 1:
                newEmployee();
                break;
            case 2:
                updateEmployee();
                break;
            case 3:
            	fireEmployee();
                break;
            case 4:
            	showEmployeeList();
                break;
            case 5:
            	searchEmployee();
                break;
            case 6:
            	sortEmployee();
                break;
            case 7:
                break;
            case 8:
                break;
            case 9:
                printf("Thoat chuong trinh.\n");
                return 0;
            default:
                printf("Lua chon cua ban khong hop le!!!\n");
        }
    }
    return 0;
}

void printMenu() {
    printf("+-------------------------MENU-------------------------+\n");
    printf("|%-54s|\n", "1. Them moi nhan vien.");
    printf("|%-54s|\n", "2. Cap nhat ho so.");
    printf("|%-54s|\n", "3. Xa thai/Nghi");
    printf("|%-54s|\n", "4. Hien thi danh sach");
    printf("|%-54s|\n", "5. Tra cuu.");
    printf("|%-54s|\n", "6. Sap xep danh sach");
    printf("|%-54s|\n", "7. Cham cong ngay");
    printf("|%-54s|\n", "8. Xem bang cong");
    printf("|%-54s|\n", "9. Thoat chuong trinh");
    printf("+------------------------------------------------------+\n");
}

void newEmployee() {
    int n;
    char buf[128];

    while (1) {
        printf("Nhap so nhan vien ban muon them: ");
        if (!fgets(buf, sizeof(buf), stdin)) return;
        removeNewline(buf);
        if (strlen(buf) == 0) {
            printf("Khong duoc de trong\n");
            continue;
        }
        if (sscanf(buf, "%d", &n) != 1 || n <= 0) {
            printf("Vui long nhap mot so nguyen duong hop le.\n");
            continue;
        }
        if (n > MAX - size) {
            printf("Chi con cho %d nhan vien. Nhap lai.\n", MAX - size);
            continue;
        }
        break;
    }

    for (int i = 0; i < n; i++) {
        printf("------------Nhap thong tin nhan vien thu %d---------------\n", i + 1);
        while (1) {
            printf("Nhap ma nhan vien: ");
            if (!fgets(employees[size].empId, sizeof(employees[size].empId), stdin)) return;
            removeNewline(employees[size].empId);
            trim(employees[size].empId);

            if (strlen(employees[size].empId) == 0 || isEmptyOrSpace(employees[size].empId)) {
                printf("empId khong duoc de trong!\n");
                continue;
            }
            if (indexByEmployeeId(employees[size].empId) != -1) {
                printf("empId trung!!! Vui long nhap lai.\n");
                continue;
            }
            break;
        }

        while (1) {
            printf("Nhap ten nhan vien: ");
            if (!fgets(employees[size].name, sizeof(employees[size].name), stdin)) return;
            removeNewline(employees[size].name);
            trim(employees[size].name);
            if (strlen(employees[size].name) == 0) {
                printf("name khong duoc de trong!\n");
                continue;
            }
            break;
        }
        while (1) {
            printf("Nhap chuc vu nhan vien: ");
            if (!fgets(employees[size].position, sizeof(employees[size].position), stdin)) return;
            removeNewline(employees[size].position);
            trim(employees[size].position);
            if (strlen(employees[size].position) == 0) {
                printf("Chuc vu khong duoc de trong!! Vui long nhap lai\n");
                continue;
            }
            break;
        }

        while (1) {
            char input[50];
            printf("Nhap luong co ban: ");
            if (!fgets(input, sizeof(input), stdin)) return;
            removeNewline(input);
            trim(input);
            if (strlen(input) == 0) {
                printf("Luong khong duoc de trong!\n");
                continue;
            }
            if (sscanf(input, "%lf", &employees[size].baseSalary) != 1 || employees[size].baseSalary <= 0) {
                printf("Vui long nhap mot so duong hop le!\n");
                continue;
            }
            break;
        }

        while (1) {
            char input[50];
            printf("Nhap ngay cong: ");
            if (!fgets(input, sizeof(input), stdin)) return;
            removeNewline(input);
            trim(input);
            if (strlen(input) == 0) {
                printf("Ngay cong khong duoc de trong!\n");
                continue;
            }
            if (sscanf(input, "%d", &employees[size].workDay) != 1 || employees[size].workDay <= 0) {
                printf("Vui long nhap so nguyen duong hop le!\n");
                continue;
            }
            break;
        }

        size++;
        printf("Them nhan vien thanh cong!!!\n");
    }
}

void updateEmployee() {
    char editId[20];
    printf("Nhap ma nhan vien cap nhat thong tin: ");
    scanf("%s", editId);
    getchar();

    int index = indexByEmployeeId(editId);
    if (index < 0) {
        printf("Khong tim thay ma phu hop !!!\n");
        return;
    }

    printf("\n--- Thong tin nhan vien truoc khi cap nhat ---\n");
    printf("+---+--------+----------------------+-----------------+------------------+-----------------+\n");
    printf("| %-10s | %-20s | %-15s | %-15s  | %-15s |\n", "MA", "Ten nhan vien","chuc vu","luong","Ngay cong");
    printf("+---+--------+----------------------+-----------------+------------------+-----------------+\n");
    printf("| %-10s | %-20s | %-15s | %-16.2f | %-15d |\n",
           employees[index].empId,
           employees[index].name,
           employees[index].position,
           employees[index].baseSalary,
           employees[index].workDay);
	printf("+---+--------+----------------------+-----------------+------------------+-----------------+\n");
    printf("Nhap chuc vu moi: ");
    fgets(employees[index].position, sizeof(employees[index].position), stdin);
    removeNewline(employees[index].position);

    printf("Nhap luong co ban moi: ");
    scanf("%lf", &employees[index].baseSalary);
    getchar();

    printf("Cap nhat thanh cong!\n");

    printf("\n--- Thong tin sau khi cap nhat ---\n");
    printf("| %-10s | %-28s | %-15s | %10.2f | %10d |\n",
           employees[index].empId,
           employees[index].name,
           employees[index].position,
           employees[index].baseSalary,
           employees[index].workDay);
}
void fireEmployee() {
    char deleteEmpId[20];
    printf("Nhap ma nhan vien can xoa: ");
    fgets(deleteEmpId, sizeof(deleteEmpId), stdin);
    removeNewline(deleteEmpId);
    
    if (strlen(deleteEmpId) == 0) {
        printf("Ma nhan vien khong duoc de trong.\n");
        return;
    }
    int index = indexByEmployeeId(deleteEmpId);
    if (index < 0) {
        printf("Khong tim thay nhan vien co ma %s.\n", deleteEmpId);
        return;
    }
    for (int i = index; i < size - 1; i++) {
        employees[i] = employees[i + 1];
    }
    size--;

    printf("Xoa nhan vien %s thanh cong.\n", deleteEmpId);
}
void showEmployeeList() {
    if (size == 0) {
        printf("Danh sach nhan vien hien dang trong.\n");
        return;
    }

    int totalPages = (size + 4) / 5;
    int page;

    printf("Danh sach co %d trang. Hay nhap so trang muon xem: ", totalPages);
    scanf("%d", &page);
    getchar();

    if (page <= 0 || page > totalPages) {
        printf("So trang khong hop le! (1 -> %d)\n", totalPages);
        return;
    }

    printf("\nDanh sach co %d trang, ban dang o trang thu %d.\n", totalPages, page);
    printf("Ma NV - Ten NV - Chuc vu - Luong co ban - So ngay cong\n");

    int start = (page - 1) * 5;
    int end = start + 5;
    if (end > size) end = size;

    for (int i = start; i < end; i++) {
        printf("%s - %s - %s - %.0lf - %d\n",
            employees[i].empId,
            employees[i].name,
            employees[i].position,
            employees[i].baseSalary,
            employees[i].workDay
        );
    }
}
void searchEmployee() {
    char searchName[50];

    printf("Nhap ten hoac mot phan ten nhan vien can tim: ");
    fgets(searchName, sizeof(searchName), stdin);
    removeNewline(searchName);
    trim(searchName);

    if (strlen(searchName) == 0 || isEmptyOrSpace(searchName)) {
        printf("Ten tim kiem khong duoc de trong!\n");
        return;
    }

    char searchLower[50];
    strcpy(searchLower, searchName);
    for (int i = 0; searchLower[i]; i++) {
        searchLower[i] = tolower(searchLower[i]);
    }

    int found = 0;

    printf("\nKet qua tim kiem voi tu khoa \"%s\":\n", searchName);
    printf("+----+----------------------+---------------+-----------+-----------+\n");
    printf("| %-3s | %-20s | %-13s | %-9s | %-9s |\n",
           "ID", "Ten NV", "Chuc vu", "Luong", "Ngay cong");
    printf("+----+----------------------+---------------+-----------+-----------+\n");

    for (int i = 0; i < size; i++) {
        char nameLower[50];
        strcpy(nameLower, employees[i].name);
        for (int j = 0; nameLower[j]; j++) {
            nameLower[j] = tolower(nameLower[j]);
        }

        if (strstr(nameLower, searchLower) != NULL) {
            found = 1;
            printf("| %-3s | %-20s | %-13s | %-9.0lf | %-9d |\n",
                   employees[i].empId,
                   employees[i].name,
                   employees[i].position,
                   employees[i].baseSalary,
                   employees[i].workDay);
        }
    }

    printf("+----+----------------------+---------------+-----------+-----------+\n");

    if (!found) {
        printf("Khong tim thay nhan vien phu hop voi ten: %s\n", searchName);
    }
}
void sortEmployee() {
    if (size == 0) {
        printf("Danh sach nhan vien hien dang trong.\n");
        return;
    }

    int sortOrder;
    printf("\n--- SAP XEP DANH SACH THEO LUONG CO BAN ---\n");
    printf("1. Tang dan\n");
    printf("2. Giam dan\n");
    printf("Nhap lua chon: ");
    scanf("%d", &sortOrder);
    getchar(); 

    if (sortOrder != 1 && sortOrder != 2) {
        printf("Lua chon khong hop le! Chi chon 1 hoac 2.\n");
        return;
    }
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            int condition = 0;

            if (sortOrder == 1) { 
                condition = (employees[j].baseSalary > employees[j+1].baseSalary);
            } else { 
                condition = (employees[j].baseSalary < employees[j+1].baseSalary);
            }

            if (condition) {
                struct Employee temp = employees[j];
                employees[j] = employees[j+1];
                employees[j+1] = temp;
            }
        }
    }

    printf("\n--- DANH SACH SAU KHI SAP XEP ---\n");
    printf("Ma NV - Ten NV - Chuc vu - Luong co ban - So ngay cong\n");

    for (int i = 0; i < size; i++) {
        printf("%s - %s - %s - %.0lf - %d\n",
            employees[i].empId,
            employees[i].name,
            employees[i].position,
            employees[i].baseSalary,
            employees[i].workDay
        );
    }
}



