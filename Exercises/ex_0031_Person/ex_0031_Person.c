// Author: HE-Arc

// Standard includes
#include <stdio.h>
#include <string.h>

// Local includes
#include "ex_0031_Person.h"
 
// Function definitions
// TODO: implement ex_0031_Person
void ex_0031_Person(void) {
    Person persons[10] = {
        {"Knuth", "Donald", 1938},
        {"Kernighan", "Brian", 1942},
        {"Ritchie", "Dennis", 1941},
        {"Thompson", "Ken", 1943},
        {"Minsky", "Marvin", 1927},
        {"Dijkstra", "Edsger", 1930},
        {"Stroustrup", "Bjarne", 1950}
    };

    int count = 0;
    while (count < 10 && persons[count].name[0] != '\0') {
        count++;
    }

    printf("%d Persons\n", count);

    printf("Persons less than 80 years old:\n");
    for (int i = 0; i < count; i++) {
        int age = 2020 - persons[i].date;
        if (age < 80) {
            printf("%s %s %d years\n", persons[i].surname, persons[i].name, age);
        }
    }

    int first_idx = 0;
    int last_idx = 0;

    for (int i = 1; i < count; i++) {
        if (strcmp(persons[i].name, persons[first_idx].name) < 0) {
            first_idx = i;
        }
        if (strcmp(persons[i].name, persons[last_idx].name) > 0) {
            last_idx = i;
        }
    }

    printf("\nAlphabetic order:\n");
    printf("The first is: %s\n", persons[first_idx].name);
    printf("The last is: %s\n", persons[last_idx].name);
}