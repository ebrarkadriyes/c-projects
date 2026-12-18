#include <stdio.h>
#define MAX_READINGS 100

typedef struct {
    int id;
    float temperature;
} Reading;

int addReading(Reading *arr, int count, int id, float temp);
float findMax(const Reading *arr, int count);
float findMin(const Reading *arr, int count);
float findAverage(const Reading *arr, int count);
void printAnomalies(const Reading *arr, int count, float threshold);
int loadFromFile(const char *filename, Reading *arr);

int main(){
    Reading readings[MAX_READINGS];
    int count = 0;
    count = loadFromFile("data.txt", readings);
    if(count == -1){
        printf("ERROR\n");
        return 1;
    }
    float min = findMin(readings, count);
    float max = findMax(readings, count);
    float avg = findAverage(readings, count);
    printf("Min: %.2f | Max: %.2f | Average: %.2f\n", min, max, avg);
    printAnomalies(readings, count, 60);
    return 0;
}

//methods
int addReading(Reading *arr, int count, int id, float temp){
    if(count >= MAX_READINGS){
        return -1;
    }
    arr[count].id = id;
    arr[count].temperature = temp;
    return count+1;
}
float findMax(const Reading *arr, int count){
    if(count==0){
        return 0.0;
    }
    float max = arr[0].temperature;
    for(int i=1; i<count; i++){
        if(arr[i].temperature > max){
            max = arr[i].temperature;
        }
    }
    return max;
}
float findMin(const Reading *arr, int count){
    if(count==0){
        return 0.0;
    }
    float min = arr[0].temperature;
    for(int i=1; i<count; i++){
        if(arr[i].temperature < min){
            min = arr[i].temperature;
        }
    }
    return min;
}
float findAverage(const Reading *arr, int count){
    if(count==0){
        return 0.0;
    }
    float total = 0;
    for(int i=0; i<count; i++){
        total += arr[i].temperature;
    }
    return total/count;
}
void printAnomalies(const Reading *arr, int count, float threshold){
    printf("Anomalies (>%.1f):\n", threshold);
    int anomalies = 0;
    for(int i = 0; i<count; i++){
        if(arr[i].temperature > threshold){
            printf("ID: %d | Temp: %.1f\n", arr[i].id, arr[i].temperature);
            anomalies ++;
        }
    }
    if(anomalies == 0){
        printf("No anomalies found.\n");
    }
}
int loadFromFile(const char *filename, Reading *arr){
    FILE *f = fopen(filename, "r");
    if (f == NULL){
        printf("File couldn't be opened.\n");
        return -1;
    }
    int count = 0;
    int id;
    float temp;
    while(count < MAX_READINGS && fscanf(f, "%d %f", &id, &temp) == 2){
        arr[count].id = id;
        arr[count].temperature = temp;
        count ++;
    }
    printf("Readings loaded: %d\n", count);
    fclose(f);
    return count;
}