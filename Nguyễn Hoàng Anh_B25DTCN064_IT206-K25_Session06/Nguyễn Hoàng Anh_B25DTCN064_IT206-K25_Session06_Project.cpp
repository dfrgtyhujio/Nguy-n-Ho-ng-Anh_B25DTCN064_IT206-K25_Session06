#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX 100
#define PAGE_SIZE 10

/* ================= STRUCT ================= */

typedef struct {
    int day, month, year;
} Date;

typedef struct {
    int bookId;
    char title[50];
    char author[50];
    int publishYear;
    int quantity;
} Book;

typedef struct {
    int borrowId;
    int bookId;
    Date borrowDate;
    Date returnDate;
    char borrowerName[50];
    int status; // 1: dang muon | 0: da tra
} Borrow;

/* ================= INPUT ================= */

void trimLeft(char *s) {
    int i = 0;
    while (isspace(s[i])) i++;
    if (i > 0) memmove(s, s + i, strlen(s + i) + 1);
}

int inputInt(const char *msg, int min) {
    char buf[20];
    int x;
    while (1) {
        printf("%s", msg);
        fgets(buf, sizeof(buf), stdin);
        if (sscanf(buf, "%d", &x) == 1 && x >= min)
            return x;
        printf("Nhap sai. Thu lai!\n");
    }
}

void inputString(char *s, int size, const char *msg) {
    while (1) {
        printf("%s", msg);
        fgets(s, size, stdin);
        s[strcspn(s, "\n")] = '\0';
        trimLeft(s);
        if (strlen(s) > 0) return;
        printf("Khong duoc rong!\n");
    }
}

/* ================= DATE ================= */

int isLeap(int y) {
    return (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
}

int isValidDate(Date d) {
    int md[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if (d.year < 1900 || d.month < 1 || d.month > 12) return 0;
    if (d.month == 2 && isLeap(d.year)) md[2] = 29;
    return d.day >= 1 && d.day <= md[d.month];
}

int isAfter(Date a, Date b) {
    if (a.year != b.year) return a.year > b.year;
    if (a.month != b.month) return a.month > b.month;
    return a.day > b.day;
}

Date inputDate(const char *msg, int allowEmpty) {
    Date d;
    printf("%s\n", msg);
    while (1) {
        d.day = inputInt("  Ngay: ", 0);
        if (allowEmpty && d.day == 0) return (Date){0,0,0};
        d.month = inputInt("  Thang: ", 1);
        d.year = inputInt("  Nam: ", 1900);
        if (isValidDate(d)) return d;
        printf("Ngay khong hop le!\n");
    }
}

/* ================= BOOK ================= */

int isUniqueTitle(Book b[], int n, const char *title) {
    for (int i = 0; i < n; i++)
        if (strcmp(b[i].title, title) == 0)
            return 0;
    return 1;
}

void inputBook(Book b[], int idx) {
    do {
        inputString(b[idx].title, 50, "Ten sach: ");
    } while (!isUniqueTitle(b, idx, b[idx].title));

    inputString(b[idx].author, 50, "Tac gia: ");
    b[idx].publishYear = inputInt("Nam XB: ", 1901);
    b[idx].quantity = inputInt("So luong: ", 1);
}

void addBook(Book b[], int *n, int *nextId) {
    b[*n].bookId = (*nextId)++;
    inputBook(b, *n);
    (*n)++;
}

void updateBook(Book b[], int n) {
    int id = inputInt("Nhap ID sach: ", 1);
    for (int i = 0; i < n; i++)
        if (b[i].bookId == id) {
            inputBook(b, i);
            printf("Cap nhat thanh cong!\n");
            return;
        }
    printf("Khong tim thay sach!\n");
}

void deleteBook(Book b[], int *n, Borrow br[], int nBr) {
    int id = inputInt("Nhap ID can xoa: ", 1);
    for (int i = 0; i < nBr; i++)
        if (br[i].bookId == id && br[i].status == 1) {
            printf("Sach dang duoc muon, khong the xoa!\n");
            return;
        }

    for (int i = 0; i < *n; i++)
        if (b[i].bookId == id) {
            for (int j = i; j < *n - 1; j++) b[j] = b[j + 1];
            (*n)--;
            printf("Da xoa sach!\n");
            return;
        }
    printf("Khong tim thay sach!\n");
}

void searchBook(Book b[], int n) {
    char key[50];
    inputString(key, 50, "Nhap ten can tim: ");
    for (int i = 0; i < n; i++)
        if (strstr(strlwr(b[i].title), strlwr(key)))
            printf("%d | %s | %s\n", b[i].bookId, b[i].title, b[i].author);
}

/* ================= PAGINATION ================= */

void paginateBooks(Book b[], int n) {
    int page = 1, total = (n + PAGE_SIZE - 1) / PAGE_SIZE;
    while (page >= 1 && page <= total) {
        system("cls||clear");
        printf("Trang %d/%d\n", page, total);
        for (int i = (page - 1) * PAGE_SIZE; i < page * PAGE_SIZE && i < n; i++)
            printf("%d | %s | %s | %d | %d\n",
                   b[i].bookId, b[i].title, b[i].author,
                   b[i].publishYear, b[i].quantity);

        printf("1.Truoc  2.Thoat  3.Sau: ");
        int c = inputInt("", 1);
        if (c == 1 && page > 1) page--;
        else if (c == 3 && page < total) page++;
        else if (c == 2) break;
    }
}

/* ================= BORROW ================= */

void addBorrow(Borrow br[], int *nBr, int *nextId, Book b[], int n) {
    int bookId = inputInt("Nhap ID sach: ", 1);
    int idx = -1;
    for (int i = 0; i < n; i++)
        if (b[i].bookId == bookId) idx = i;

    if (idx == -1 || b[idx].quantity == 0) {
        printf("Khong the muon!\n");
        return;
    }

    br[*nBr].borrowId = (*nextId)++;
    br[*nBr].bookId = bookId;
    br[*nBr].borrowDate = inputDate("Ngay muon:", 0);
    br[*nBr].returnDate = inputDate("Ngay tra (0 neu bo trong):", 1);
    inputString(br[*nBr].borrowerName, 50, "Nguoi muon: ");
    br[*nBr].status = 1;
    b[idx].quantity--;
    (*nBr)++;
}

void returnBook(Borrow br[], int nBr, Book b[], int n) {
    int id = inputInt("Nhap ID phieu: ", 1);
    for (int i = 0; i < nBr; i++)
        if (br[i].borrowId == id && br[i].status == 1) {
            if (br[i].returnDate.day == 0)
                br[i].returnDate = inputDate("Nhap ngay tra:", 0);
            br[i].status = 0;
            for (int j = 0; j < n; j++)
                if (b[j].bookId == br[i].bookId) b[j].quantity++;
            printf("Tra sach thanh cong!\n");
            return;
        }
    printf("Khong tim thay phieu!\n");
}

void paginateBorrows(Borrow br[], int n) {
    int page = 1, total = (n + PAGE_SIZE - 1) / PAGE_SIZE;
    while (page >= 1 && page <= total) {
        system("cls||clear");
        printf("Trang %d/%d\n", page, total);
        for (int i = (page - 1) * PAGE_SIZE; i < page * PAGE_SIZE && i < n; i++)
            printf("%d | %d | %s | %s\n",
                   br[i].borrowId, br[i].bookId,
                   br[i].borrowerName,
                   br[i].status ? "Dang muon" : "Da tra");

        printf("1.Truoc 2.Thoat 3.Sau: ");
        int c = inputInt("", 1);
        if (c == 1 && page > 1) page--;
        else if (c == 3 && page < total) page++;
        else if (c == 2) break;
    }
}

/* ================= MAIN ================= */

int main() {
    Book books[MAX];
    Borrow borrows[MAX];
    int nBook = 0, nBorrow = 0;
    int nextBookId = 1, nextBorrowId = 1;
    int c, cb;

    do {
        printf("\n1. Quan ly sach\n2. Quan ly muon\n0. Thoat\n");
        c = inputInt("Chon: ", 0);

        if (c == 1) {
            do {
                printf("\n1.Them 2.Sua 3.Hien thi 4.Xoa 5.Tim 0.Back\n");
                cb = inputInt("Chon: ", 0);
                if (cb == 1) addBook(books, &nBook, &nextBookId);
                if (cb == 2) updateBook(books, nBook);
                if (cb == 3) paginateBooks(books, nBook);
                if (cb == 4) deleteBook(books, &nBook, borrows, nBorrow);
                if (cb == 5) searchBook(books, nBook);
            } while (cb != 0);
        }

        if (c == 2) {
            do {
                printf("\n1.Muon 2.Tra 3.Hien thi 0.Back\n");
                cb = inputInt("Chon: ", 0);
                if (cb == 1) addBorrow(borrows, &nBorrow, &nextBorrowId, books, nBook);
                if (cb == 2) returnBook(borrows, nBorrow, books, nBook);
                if (cb == 3) paginateBorrows(borrows, nBorrow);
            } while (cb != 0);
        }

    } while (c != 0);

    return 0;
}
