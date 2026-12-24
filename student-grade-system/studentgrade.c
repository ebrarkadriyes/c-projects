#include <stdio.h>
#include <string.h>

#define MAX_STUDENT 30
typedef struct
{
    int id;
    char name[30];
    float midterm_grade;
    float final_grade;
    char letter_grade[3];
    float avrg;
} StudentGrades;

int readInt(const char *prompt, int *out);
int readFloat(const char *prompt, float *out);
void letterGrades(float Grade, int number, StudentGrades *student);
float avg(float midterm, float final);
int askInt(const char *prompt, int *out);
int askGrade(const char *prompt, float *out);

int main()
{
    int x = 1;
    printf("Welcome to Student Grades Management System!\n\n");
    StudentGrades s[MAX_STUDENT];
    int number = 0;
    while (x)
    {
        printf("1. Add New Student\n");
        printf("2. Display All Students\n");
        printf("3. Calculate Class Average & Pass/Fail Count\n");
        printf("4. Find Top Performing Student\n");
        printf("5. Exit\n\n");
        int secim = 0;
        if(askInt("Please press the number according to what you want to do: ", &secim) != 1){break;}
        switch (secim)
        {
        case 1:
        {
            if (number >= MAX_STUDENT)
            {
                printf("Class is full.\n");
                break;
            }
            
            if(askInt("ID: ", &s[number].id) != 1){break;}

            printf("Name: ");
            if (fgets(s[number].name, sizeof(s[number].name), stdin) == NULL)
            {
                printf("Name not entered.\n");
                break;
            }
            s[number].name[strcspn(s[number].name, "\n")] = '\0';

            if (askGrade("Midterm: ", &s[number].midterm_grade) != 1 )
            {
                break;
            }
            if (askGrade("Final: ", &s[number].final_grade) != 1)
            {
                break;
            }

            printf("Calculating letter grades...\n");

            letterGrades(s[number].midterm_grade, 0, &s[number]);
            letterGrades(s[number].final_grade, 1, &s[number]);
            letterGrades(avg(s[number].midterm_grade, s[number].final_grade), 2, &s[number]);

            printf("Calculating done. Midterm: %c, Final: %c, General: %c\n\n", s[number].letter_grade[0], s[number].letter_grade[1], s[number].letter_grade[2]);
            number += 1;
            break;
        }
        case 2:
        {
            if (number == 0)
            {
                printf("No students registered yet.\n");
                break;
            }
            for (int i = 0; i < number; i++)
            {
                printf("Name: %s, ID: %d, Letter Grades: %c | %c | %c\n", s[i].name, s[i].id, s[i].letter_grade[0], s[i].letter_grade[1], s[i].letter_grade[2]);
            }
            break;
        }
        case 3:
        {
            if (number == 0)
            {
                printf("No students registered yet.\n");
                break;
            }
            // class average
            float total = 0;
            for (int i = 0; i < number; i++)
            {
                total += avg(s[i].final_grade, s[i].midterm_grade);
            }
            total = total / number;
            printf("Class average is %.2f.\n", total);
            // pass-fail count
            int pass = 0;
            int fail = 0;
            for (int i = 0; i < number; i++)
            {
                if (s[i].letter_grade[2] >= 'E')
                {
                    fail++;
                }
                else
                {
                    pass++;
                }
            }
            printf("Count of passes: %d | Count of fails: %d\n", pass, fail);
            break;
        }
        case 4:
        {
            if (number == 0)
            {
                printf("No students registered yet.\n");
                break;
            }
            StudentGrades best = s[0];
            best.avrg = avg(best.final_grade, best.midterm_grade);
            for (int i = 0; i < number; i++)
            {
                s[i].avrg = avg(s[i].final_grade, s[i].midterm_grade);
                if (s[i].avrg > best.avrg)
                {
                    best = s[i];
                }
            }
            printf("Best student is %s with an average of %.2f.\n", best.name, best.avrg);
            break;
        }
        case 5:
        {
            x = 0;
            break;
        }
        default:
        {
            printf("Please enter according to the options.\n");
            break;
        }
        }
    }

    return 0;
}

int readInt(const char *prompt, int *out)
{
    char buf[64];
    printf("%s", prompt);
    if (fgets(buf, sizeof(buf), stdin) == NULL)
    {
        return -1; // no input error code
    }
    if (sscanf(buf, "%d", out) != 1)
    {
        return -2; // no number entered error code
    }
    return 1;
}
int readFloat(const char *prompt, float *out)
{
    char buf[64];
    printf("%s", prompt);
    if (fgets(buf, sizeof(buf), stdin) == NULL)
    {
        return -1; // no input error code
    }
    if (sscanf(buf, "%f", out) != 1)
    {
        return -2; // no number entered error code
    }
    return 1;
}
void letterGrades(float Grade, int number, StudentGrades *student)
{
    if (Grade >= 90)
    {
        student->letter_grade[number] = 'A';
    }
    else if (Grade >= 80)
    {
        student->letter_grade[number] = 'B';
    }
    else if (Grade >= 70)
    {
        student->letter_grade[number] = 'C';
    }
    else if (Grade >= 60)
    {
        student->letter_grade[number] = 'D';
    }
    else if (Grade >= 50)
    {
        student->letter_grade[number] = 'E';
    }
    else if (Grade >= 40)
    {
        student->letter_grade[number] = 'F';
    }
    else
    {
        student->letter_grade[number] = 'G';
    }
}
float avg(float midterm, float final)
{
    return (midterm + final) / 2;
}
int askInt(const char *prompt, int *out){
    int r;
    while((r=readInt(prompt, out))==-2){
        printf("Invalid input, try again.\n");
    }
    return r;
}
int askGrade(const char *prompt, float *out){
    int r;
    
    while((r=readFloat(prompt, out))==-2||(r==1 && (*out<0 || *out>100))){
        if(r==-2){
            printf("Invalid input, try again.\n");
        }
        else{
            printf("Grade must be between 0 and 100.\n");
        }
    }
    return r;
}