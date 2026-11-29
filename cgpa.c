#include <stdio.h>

int main(void) {
    int n;
    double total_points = 0.0, total_credits = 0.0;

    printf("Number of semesters: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of semesters.\n");
        return 1;
    }

    for (int s = 1; s <= n; s++) {
        int m;
        double sem_points = 0.0, sem_credits = 0.0;

        printf("\nSemester %d: number of subjects: ", s);
        if (scanf("%d", &m) != 1 || m <= 0) {
            printf("Invalid number of subjects.\n");
            return 1;
        }

        for (int i = 1; i <= m; i++) {
            double credits, grade_point;

            printf("  Subject %d credits: ", i);
            if (scanf("%lf", &credits) != 1 || credits <= 0) {
                printf("Invalid credits.\n");
                return 1;
            }

            printf("  Subject %d grade point (0-10): ", i);
            if (scanf("%lf", &grade_point) != 1 || grade_point < 0 || grade_point > 10) {
                printf("Invalid grade point.\n");
                return 1;
            }

            sem_points  += credits * grade_point;
            sem_credits += credits;
        }

        printf("  SGPA: %.2f\n", sem_points / sem_credits);

        total_points  += sem_points;
        total_credits += sem_credits;
    }

    double cgpa = total_points / total_credits;
    printf("\nCGPA: %.2f\n", cgpa);
    printf("Approx. percentage: %.2f%%\n", cgpa * 9.5);

    return 0;
}
