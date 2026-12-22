#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    float temperature;
} Reading;
typedef struct {
    Reading *data;
    int size;
    int capacity;
} ReadingList;

int initList(ReadingList *list);
int addReading(ReadingList *list, int id, float temp);
float findMax(const ReadingList *list);
float findMin(const ReadingList *list);
float findAverage(const ReadingList *list);
void printAnomalies(const ReadingList *list, float threshold);
int loadFromFile(const char *filename, ReadingList *list);
int removeReading(ReadingList *list, int id);
void freeList(ReadingList *list);

int readInt(const char *prompt, int *out);
int readFloat(const char *prompt, float *out);
void printAll(const ReadingList *list);


int main(){
    ReadingList list;
    int control;
    control = initList(&list);
    if(control == -1){
        printf("initList ERROR.");
        return 1;
    }
    control = loadFromFile("data.txt", &list);
    if(control == -1){
        printf("loadFromFile ERROR.");
        freeList(&list);
        return 1;
    }
    control = addReading(&list, 6, 30.0f);
    if(control == -1){
        printf("addReading ERROR.");
        freeList(&list);
        return 1;
    }
    float min = findMin(&list);
    float max = findMax(&list);
    float avg = findAverage(&list);
    printf("Min: %.2f | Max: %.2f | Average: %.2f\n", min, max, avg);
    printAnomalies(&list, 60);
    control = removeReading(&list, 4);
    if(control == -1){
        freeList(&list);
        return 1;
    }
    freeList(&list);
    return 0;
}

//methods
int initList(ReadingList *list){
    list->data = malloc(4*sizeof(Reading));
    if(list->data == NULL){
        return -1;
    }
    list->capacity=4;
    list->size=0;
    return 0;
}
int addReading(ReadingList *list, int id, float temp){
    if(list->size == list->capacity){
        Reading *newData = realloc(list->data, list->size*2*(sizeof(Reading)));
        if(newData != NULL){
            list->data = newData;
            list->capacity *= 2;
        }
        else{
            return -1;
        }
    }
    list->data[list->size].id = id;
    list->data[list->size].temperature = temp;
    list->size ++;
    return 0;
}
float findMax(const ReadingList *list){
    if(list->size==0){
        return 0.0;
    }
    float max = list->data[0].temperature;
    for(int i=1; i<list->size; i++){
        if(list->data[i].temperature > max){
            max = list->data[i].temperature;
        }
    }
    return max;
}
float findMin(const ReadingList *list){
    if(list->size==0){
        return 0.0;
    }
    float min = list->data[0].temperature;
    for(int i=1; i<list->size; i++){
        if(list->data[i].temperature < min){
            min = list->data[i].temperature;
        }
    }
    return min;
}
float findAverage(const ReadingList *list){
    if(list->size==0){
        return 0.0;
    }
    float total = 0;
    for(int i=0; i<list->size; i++){
        total += list->data[i].temperature;
    }
    return total/list->size;
}
void printAnomalies(const ReadingList *list, float threshold){
    printf("Anomalies (>%.1f):\n", threshold);
    int anomalies = 0;
    for(int i = 0; i<list->size; i++){
        if(list->data[i].temperature > threshold){
            printf("ID: %d | Temp: %.1f\n", list->data[i].id, list->data[i].temperature);
            anomalies ++;
        }
    }
    if(anomalies == 0){
        printf("No anomalies found.\n");
    }
}
int loadFromFile(const char *filename, ReadingList *list){
    FILE *f = fopen(filename, "r");
    if (f == NULL){
        printf("File couldn't be opened.\n");
        return -1;
    }
    int count = 0;
    int id;
    float temp;
    int control;
    while(fscanf(f, "%d %f", &id, &temp) == 2){
        control = addReading(list, id, temp);
        if(control < 0){
            break;
        }
        count ++;
    }
    printf("Loaded: %d | Size: %d | Capacity: %d\n", count, list->size, list->capacity);
    fclose(f);
    return count;
}
int removeReading(ReadingList *list, int id){
    int index = -1;
    for(int i = 0; i < list->size; i++){
        if(list->data[i].id == id){
            index = i;
        }
    }
    if(index < 0){
        printf("ID not found.");
        return -1;
    }
    for(int i = index; i < list->size-1; i++){
        list->data[i] = list->data[i+1];
    }
    list->size --;
    printf("After removing ID %d: Size: %d | Max: %.2f", id, list->size, findMax(list));
    return 0;
}
void freeList(ReadingList *list){
    free(list->data);
    list->data = NULL;
    list->capacity = 0;
    list->size = 0;
}

int readInt(const char *prompt, int *out){
    char buf[64];
    printf("%s", prompt);
    if(fgets(buf, sizeof(buf), stdin) == NULL){
        return -1; //no input error code
    }
    if(sscanf(buf, "%d", out) != 1){
        return -2; //no number entered error code
    }
    return 1;
}
int readFloat(const char *prompt, float *out){
    char buf[64];
    printf("%s", prompt);
    if(fgets(buf, sizeof(buf), stdin) == NULL){
        return -1; //no input error code
    }
    if(sscanf(buf, "%f", out) != 1){
        return -2; //no number entered error code
    }
    return 1;
}
void printAll(const ReadingList *list){
    if(list->size==0){
        printf("List is empty.\n");
    }
    else{
        for(int i = 0; i < list->size ; i++){
            printf("ID: %d | Temperature: %.1f\n", list->data[i].id, list->data[i].temperature);
        }
    }
}