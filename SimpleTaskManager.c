#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[63];    //name of the task  
    int priority;   //priority of task going from 1 to 5(1 being the highest priority and 5 5 being the smallest priority)
    char desc[255];   //description of task
    int solving;     //status of resolution (finished ou pendent)pendent = 1 finished = 2   
} Func;

    Func *FUNC = NULL;//global pointer to struct, so all function can access it without trouble

    int newTask(int all); //predeclaration of functions
    int listing(int all, int menu);
    int solving(int all, int menu);
    void saveTask(int all);  
    int loadTask();          

int main() {
    int menu = 0; //variable to select menu
    int all = 0;  //initial amount of tasks in the registered

    all = loadTask();  // tries to load saved tasks, if there is none, creates a placeholder task

    int n; //varaible of selection of general options
    while (1) { //loop continues to run until user ends program
        printf("\n1-Add new task\n2-Show tasks\n3-Delete or finish tasks in the system\n4-Close Program\n");
        if (scanf("%d", &n) != 1) { //inerface control
            while (getchar() != '\n'); //stays alert in case of  \n of getchar fica alerta caso o \n do getchar
            continue;
        }
        
        if (n == 1) {
            all = newTask(all); //call new task function
            saveTask(all); //file register any changes to tasks
        }
        else if (n == 2) {
            listing(all, menu);//calls listing function
        }
        else if (n == 3) {
            all = solving(all, menu);//calls solving function
            saveTask(all); //file register any changes to tasks
        }
        else if (n == 4) {
            saveTask(all); //file register any changes left that didnt get registered 
            break; //breaks infinite loop and end program
        }else {
            printf("\nInvalid Input!\n");
        }
    }

    free(FUNC);//frees pointer from memory
    return 0;
}


void saveTask(int all) { //saves task in file
    FILE *file = fopen("tasks.txt", "w");//opens file in reading mode
    if (file == NULL) {
        printf("\nError in opening file to save!\n");
        return;
    }

    fprintf(file, "%d\n", all); //saves in file how many tasks there are in the file

    for (int i = 0; i < all; i++) { //searches the tasks 
        if (strlen(FUNC[i].name) == 0) { //if name is empty (deleted in the system),skips to the next registry 
            fprintf(file, "-\n");
        } else {
            fprintf(file, "%s\n", FUNC[i].name);
        }//if, in fact, it is a task, it is registered 
        
        fprintf(file, "%d\n", FUNC[i].priority);
        
        if (strlen(FUNC[i].desc) == 0) {
            fprintf(file, "-\n");
        } else {
            fprintf(file, "%s\n", FUNC[i].desc);
        }
        
        fprintf(file, "%d\n", FUNC[i].solving);
    }

    fclose(file);//closes file
}


int loadTask() { //coloca as tarefas no ponteiro do struct
    FILE *file = fopen("tasks.txt", "r"); //there is no changes ,therefore, opens in reading mode
    
    if (file == NULL) {
        FUNC = malloc(1 * sizeof(Func)); //  if file is empty, memory allocs just a empty initial structure 
        return 0; // starts with 0 real tasks 
    }

    int all;
    if (fscanf(file, "%d", &all) != 1 || all <= 0) { //searches by amountof registered itens 
        fclose(file); //if there is any itens , starts creating spaces to be able to register it
        FUNC = malloc(1 * sizeof(Func));
        return 0;
    }
    
    fgetc(file); // consumes o \n

    FUNC = malloc(all * sizeof(Func)); //creates space to fit all files in pointer

    for (int i = 0; i < all; i++) {   //registra all a tarefas no ponteiro
        fgets(FUNC[i].name, sizeof(FUNC[i].name), file);
        FUNC[i].name[strcspn(FUNC[i].name, "\n")] = '\0'; //searches the \n
        
        if (strcmp(FUNC[i].name, "-") == 0) {
            strcpy(FUNC[i].name, ""); //if there is no name , the task is not shown to user and is an empty task  
        }

        fscanf(file, "%d", &FUNC[i].priority); //reads priority
        fgetc(file); 

        fgets(FUNC[i].desc, sizeof(FUNC[i].desc), file);//reads description
        FUNC[i].desc[strcspn(FUNC[i].desc, "\n")] = '\0';
        
        if (strcmp(FUNC[i].desc, "-") == 0) {
            strcpy(FUNC[i].desc, "");//empty task has empty name and empty description
        }

        fscanf(file, "%d", &FUNC[i].solving);//reads if it is finished and pendent
        fgetc(file); 
    }

    fclose(file);//closes file
    return all;//warns the system how many itens were loaded 
}

int newTask(int all) {
    int empt = -1;
    for (int i = 0; i < all; i++) {    // searches for empty task (priority == 0) ,starting at index 0 until last index 
        if (FUNC[i].priority == 0) {
            empt = i; //if it finds empty priority , the task will substituted  by a new one 
            break;
        }
    }
    
    if (empt == -1) {
        Func *NFUNC = realloc(FUNC, (all + 1) * sizeof(Func));
        if(NFUNC == NULL) { //if there is this annoying mistake error (memory error)
            printf("Memory Error!\n");
            return all;
        }
        FUNC = NFUNC;
        empt = all; //increases a size preventing this error from happening
        all++;
    }
    
    printf("\nWrite the name of the new task: \n");//reads the name and its details
    scanf(" %50[^\n]", FUNC[empt].name);

    printf("\nThe level of priority goes through 1 to 5, 1 being the highest priority and 5 being the smallest priority\nWrite the level of priority of the new task(1 to 5): \n");
    scanf("%d", &FUNC[empt].priority);

    while (FUNC[empt].priority < 1 || FUNC[empt].priority > 5) {//in case priority is invalid, it will ask again until it is valid
        printf("\nInput of invalid priority!Write the level of priority of the new task (1 to 5): \n");
        scanf("%d", &FUNC[empt].priority);
    }

    printf("\nDigite uma descricao da nova tarefa: \n");
    scanf(" %254[^\n]", FUNC[empt].desc);

    FUNC[empt].solving = 1;//task is created as pendent by standart 

    return all;//refreshes any changes in amount of itens
}

int listing(int all, int menu) {
    menu = 0;//garantee that variable of control of menu is 0 to new menu manipulation 
    printf("\nList of tasks:\n");
    printf("\nWrite 1 to show all tasks\nWrite 2 to show all pendent tasks\nWrite 3 to show all tasks of a certain priority\n");
    scanf("%d", &menu);//reads menu manipulation
    
    if (menu == 1) {    //shows all the tasks of greatest priority through smallest priority ,avoiding 0 level priority
        for (int j = 1; j < 6; j++) {
            printf("\nPriority %d:\n", j);
            for (int i = 0; i < all; i++) { //prints all the task 1,2,3,4,5
                if (FUNC[i].priority == j) {
                    printf("\nName: %s\nPriority: %d\nDescription: %s\n", FUNC[i].name, FUNC[i].priority, FUNC[i].desc);
                    if (FUNC[i].solving == 1) {
                        printf("Status: Pendent\n");
                    } else {
                        printf("Status: Finished\n");
                    }
                }
            }
        }
    }
    else if (menu == 2) {//searches all the pendent status tasks 
        printf("\nPendent Tasks:\n");
        for (int i = 0; i < all; i++) { 
            if (FUNC[i].priority != 0 && FUNC[i].solving == 1) {// avoiding showing 0 level priority tasks
                printf("\nName: %s\nPriority: %d\nDescription: %s\nStatus: Pendent\n", FUNC[i].name, FUNC[i].priority, FUNC[i].desc);
            }
        }
    }
    else if (menu == 3) {
        int q;
        printf("\nWrite the level of priority you want to search(1 to 5): \n");
        scanf("%d", &q);
        while (q < 1 || q > 5) {
            printf("\nInvalid input!Write the level of priority you want to search(1 to 5): \n");
            scanf("%d", &q);
        }
        for (int i = 0; i < all; i++) { 
            if (FUNC[i].priority == q) { //procura all da mesma prioridade selecionada
                printf("\nName: %s\nPriority: %d\nDescription: %s\n", FUNC[i].name, FUNC[i].priority, FUNC[i].desc);
                if (FUNC[i].solving == 1) {
                    printf("Status: Pendent\n");
                } else {
                    printf("Status: Finished\n");
                }
            }
        }
    }
    return all;
}

int solving(int all, int menu) {
    char search[51];//armazena o que sera buscado no sistema
    printf("\nDigite 1 para marcar tarefa como solvingda e 2 para apagar tarefa\n");
    scanf("%d", &menu);//leitura para saber o que feito

    printf("\nDigite qual tarefa sera marcada como solvingda ou apagada: \n");
    scanf(" %62[^\n]", search);

    int *a = malloc(1 * sizeof(int));
    int count = 0; //how many tasks were found according to input 
    int selectt;

    for (int i = 0; i < all; i++) { 
        if (FUNC[i].priority != 0) {   // avoids 0 level priority task
            if (strstr(FUNC[i].name, search) != NULL) {
                count++;
                a = realloc(a, count * sizeof(int));
                a[count - 1] = i;// salva o id da tarefa
                printf("\nID: %d \nName: %s \nPriority: %d\nDescription: %s\nStatus: %s\n", 
                       count, FUNC[i].name, FUNC[i].priority, FUNC[i].desc, 
                       FUNC[i].solving == 1 ? "Pendent" : "Finished");
            }
        }
    }
    
    if (count == 0) {
        printf("\nNo tasks were found\n");
        free(a);//if it doesnt find it frees the memory
        return all;
    }

    printf("\nWrite the ID of the selected task: \n");
    if (scanf("%d", &selectt) != 1 || selectt < 1 || selectt > count) {//asks the ID and if it is invalid it asks again 
        while (getchar() != '\n'); 
        printf("\nInvalid ID!\n");
        free(a);
        return all;
    }
    int realIndex = a[selectt - 1];//makes that id lining up selected task 
 
    char confirm;
    printf("\nThe selected task is: %s\nDo you confirm the action? [S/N]: ", FUNC[realIndex].name);
    scanf(" %c", &confirm);//asks for confirmation

    if (confirm == 'S' || confirm == 's') {
        if (menu == 1) {
            FUNC[realIndex].solving = 2; //finishing the task
            printf("\nTask is finished :)\n");
        } else if (menu == 2) {
            FUNC[realIndex].priority = 0; 
            strcpy(FUNC[realIndex].name, ""); //clearing the task so its space can be used for future task
            printf("\nTarefa DELETED.\n");
        }
    } else {
        printf("\nOperation canceled.\n");//cancels operation if not confirmed
    }
    free(a);
    return all;
}