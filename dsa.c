#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 50

typedef struct {
    int roll;
    char name[NAME_LEN];
    float marks;
} Student;

void flush_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void display_student(Student s) {
    printf("Roll: %d\tName: %-15s\tMarks: %.2f\n", s.roll, s.name, s.marks);
}

void insert_student(Student arr[], int *n) {
    printf("Enter Roll No: ");
    scanf("%d", &arr[*n].roll);
    flush_input();
    printf("Enter Name: ");
    fgets(arr[*n].name, NAME_LEN, stdin);
    arr[*n].name[strcspn(arr[*n].name, "\n")] = '\0';
    printf("Enter Marks: ");
    scanf("%f", &arr[*n].marks);
    (*n)++;
    printf("Record added successfully!\n");
}

void display_all(Student arr[], int n) {
    if (n == 0) {
        printf("No records available.\n");
        return;
    }
    printf("\n---- Student Records ----\n");
    for (int i = 0; i < n; i++) {
        display_student(arr[i]);
    }
}

void linear_search(Student arr[], int n) {
    int roll, found = 0;
    printf("Enter Roll No to search: ");
    scanf("%d", &roll);
    for (int i = 0; i < n; i++) {
        if (arr[i].roll == roll) {
            printf("Record found:\n");
            display_student(arr[i]);
            found = 1;
            break;
        }
    }
    if (!found) printf("Record not found!\n");
}

int binary_search(Student arr[], int n, int roll) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid].roll == roll)
            return mid;
        else if (arr[mid].roll < roll)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

void merge(Student arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    Student L[n1], R[n2];
    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i].roll <= R[j].roll)
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];
}

void merge_sort(Student arr[], int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        merge_sort(arr, l, m);
        merge_sort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

int partition(Student arr[], int low, int high) {
    float pivot = arr[high].marks;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j].marks >= pivot) {
            i++;
            Student temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    Student temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return (i + 1);
}

void quick_sort(Student arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

void save_to_file(Student arr[], int n) {
    char filename[50];
    printf("Enter filename to save (e.g. data.csv): ");
    scanf("%s", filename);

    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error saving file!\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        fprintf(fp, "%d,%s,%.2f\n", arr[i].roll, arr[i].name, arr[i].marks);
    }

    fclose(fp);
    printf("Data saved to %s successfully!\n", filename);
}

int load_from_file(Student arr[]) {
    char filename[50];
    printf("Enter filename to load (e.g. data.csv): ");
    scanf("%s", filename);

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error loading file!\n");
        return 0;
    }

    int n = 0;
    while (fscanf(fp, "%d,%49[^,],%f\n", &arr[n].roll, arr[n].name, &arr[n].marks) == 3) {
        n++;
    }

    fclose(fp);
    printf("Data loaded from %s successfully!\n", filename);
    return n;
}

int main() {
    Student arr[100];
    int n = 0, choice;

    while (1) {
        printf("\n====== Student Record Management ======\n");
        printf("1. Insert Student\n");
        printf("2. Display All Students\n");
        printf("3. Linear Search by Roll\n");
        printf("4. Binary Search by Roll (Sorted)\n");
        printf("5. Sort by Roll (Merge Sort)\n");
        printf("6. Sort by Marks (Quick Sort)\n");
        printf("7. Save to File\n");
        printf("8. Load from File\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting program... Bye!\n");
            break;
        }

        switch (choice) {
        case 1:
            insert_student(arr, &n);
            break;
        case 2:
            display_all(arr, n);
            break;
        case 3:
            linear_search(arr, n);
            break;
        case 4: {
            int roll;
            printf("Enter Roll No to search: ");
            scanf("%d", &roll);
            int idx = binary_search(arr, n, roll);
            if (idx != -1)
                display_student(arr[idx]);
            else
                printf("Record not found!\n");
            break;
        }
        case 5:
            merge_sort(arr, 0, n - 1);
            printf("Records sorted by Roll (Merge Sort).\n");
            break;
        case 6:
            quick_sort(arr, 0, n - 1);
            printf("Records sorted by Marks (Quick Sort).\n");
            break;
        case 7:
            save_to_file(arr, n);
            break;
        case 8:
            n = load_from_file(arr);
            break;
        default:
            printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}