#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 30
#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 99

int main(int argc, char *argv[])
{
    char studentInfo[MAX_STUDENTS][MAX_LINE_LENGTH];
    int scores[MAX_STUDENTS];
    int studentCount = 0;
    char fileName[MAX_LINE_LENGTH];
    FILE *inputFile;
    char line[MAX_LINE_LENGTH];

    if (argc > 2) {
        fprintf(stderr, "사용법: %s [입력 파일 경로]\n", argv[0]);
        return 1;
    }

    if (argc == 2) {
        snprintf(fileName, sizeof(fileName), "%s", argv[1]);
    } else {
        printf("입력 파일 경로: ");
        if (fgets(fileName, sizeof(fileName), stdin) == NULL) {
            fprintf(stderr, "파일 경로를 읽지 못했습니다.\n");
            return 1;
        }
        fileName[strcspn(fileName, "\r\n")] = '\0';
    }

    inputFile = fopen(fileName, "r");
    if (inputFile == NULL) {
        perror("입력 파일을 열 수 없습니다");
        return 1;
    }

    while (fgets(line, sizeof(line), inputFile) != NULL) {
        char name[MAX_NAME_LENGTH + 1];
        char extra;
        int score;
        int fields;

        if (strspn(line, " \t\r\n") == strlen(line)) {
            continue;
        }

        if (studentCount == MAX_STUDENTS) {
            fprintf(stderr, "수강생은 최대 %d명까지 입력할 수 있습니다.\n", MAX_STUDENTS);
            fclose(inputFile);
            return 1;
        }

        fields = sscanf(line, "%99s %d %c", name, &score, &extra);
        if (fields != 2) {
            fprintf(stderr, "잘못된 입력 행입니다: %s", line);
            fclose(inputFile);
            return 1;
        }

        if (snprintf(studentInfo[studentCount], MAX_LINE_LENGTH, "%s %d", name, score)
            >= MAX_LINE_LENGTH) {
            fprintf(stderr, "학생 정보가 너무 깁니다.\n");
            fclose(inputFile);
            return 1;
        }
        scores[studentCount] = score;
        studentCount++;
    }

    if (ferror(inputFile)) {
        perror("입력 파일을 읽는 중 오류가 발생했습니다");
        fclose(inputFile);
        return 1;
    }
    fclose(inputFile);

    if (studentCount == 0) {
        fprintf(stderr, "입력 파일에 수강생 정보가 없습니다.\n");
        return 1;
    }

    for (int i = 0; i < studentCount - 1; i++) {
        for (int j = 0; j < studentCount - i - 1; j++) {
            if (scores[j] < scores[j + 1]) {
                int tempScore = scores[j];
                char tempInfo[MAX_LINE_LENGTH];

                scores[j] = scores[j + 1];
                scores[j + 1] = tempScore;
                strcpy(tempInfo, studentInfo[j]);
                strcpy(studentInfo[j], studentInfo[j + 1]);
                strcpy(studentInfo[j + 1], tempInfo);
            }
        }
    }

    {
        int aLimit = (studentCount * 30 + 99) / 100;
        int bLimit = (studentCount * 70 + 99) / 100;

        printf("이름 점수 학점\n");
        for (int i = 0; i < studentCount; i++) {
            char name[MAX_NAME_LENGTH + 1];
            char grade;

            if (sscanf(studentInfo[i], "%99s", name) != 1) {
                fprintf(stderr, "학생 정보를 해석하지 못했습니다.\n");
                return 1;
            }

            if (i < aLimit) {
                grade = 'A';
            } else if (i < bLimit) {
                grade = 'B';
            } else {
                grade = 'C';
            }

            printf("%s %d %c\n", name, scores[i], grade);
        }
    }

    return 0;
}