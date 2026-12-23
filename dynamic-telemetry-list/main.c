#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    if(initList(&list) == -1){
        printf("initList ERROR.\n");
        return 1;
    }
    int choice = -1;
    char fileName[256];
    int id;
    float temperature;
    float min;
    float max;
    float avg;
    float threshold;

    do{
        printf("\n1. Load readings from file\n");
        printf("2. Add reading\n");
        printf("3. Remove reading by ID\n");
        printf("4. Show statistics (min / max / average)\n");
        printf("5. Show anomalies\n");
        printf("6. Show all readings\n");
        printf("0. Exit\n");

        int r = readInt("Choice: ", &choice);
        if(r == -1){
            break;                       
        }
        if(r == -2){
            printf("Invalid input.\n");
            choice = -1;
            continue;
        }
        
        switch(choice){
            case 1: {
                printf("Please enter the name of the file you want to load: ");
                if(fgets(fileName, sizeof(fileName), stdin)==NULL){
                    printf("File name not entered.");
                    break;
                }
                fileName[strcspn(fileName, "\n")] = '\0';
                if(!loadFromFile(fileName, &list)){
                    printf("loadFromFile ERROR.");
                    break;
                }
                break;
            }
            case 2: {
                printf("Please enter the ID and temperature of the reading. ");
                if(readInt("ID: ", &id) !=1 || readFloat("Temp: ", &temperature) !=1){
                    printf("Invalid input.");
                    break;
                }
                else{
                    if(addReading(&list, id, temperature)==-1){
                        printf("addReading ERROR.");
                        break;
                    }
                    printf("Reading added.");
                    break;
                }
            }
            case 3: {
                printf("Please enter the ID you want to remove: ");
                if(readInt("ID: ", &id) ==1){
                    if(removeReading(&list, id)==-1){
                        break;
                    }
                    printf("ID %d successfully removed.\n", id);
                    break;
                }
                else{
                    printf("ID not valid.\n");
                    break;
                }
            }
            case 4: {
                min = findMin(&list);
                max = findMax(&list);
                avg = findAverage(&list);
                printf("Min: %.2f | Max: %.2f | Average: %.2f\n", min, max, avg);
                break;
            }
            case 5: {
                if(readFloat("Please enter a threshold: ", &threshold) == 1){
                    printAnomalies(&list, threshold);
                    break;
                }
                else{
                    printf("Threshold not valid.");
                    break;
                }
            }
            case 6: {
                printAll(&list);
                break;
            }
            case 0: {
                freeList(&list);
                break;
            }
        }
    } while(choice != 0);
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
        printf("ID not found.\n");
        return 1;
    }
    for(int i = index; i < list->size-1; i++){
        list->data[i] = list->data[i+1];
    }
    list->size --;
    printf("After removing ID %d: Size: %d | Max: %.2f\n", id, list->size, findMax(list));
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