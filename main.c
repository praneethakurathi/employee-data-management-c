#include<stdio.h>
#include<string.h>
#include<pthread.h>
#include"employee.h"
 
json_object *employees = NULL;
json_object *root;
 
 
void *get_employee_thread(void *arg)
{
        int in_id;
 
        while(1)
        {
                printf("Enter Employee ID : ");
                scanf("%d", &in_id);
 
                if(get_employee_data(employees, in_id))
                        break;
 
                printf("Employee not found\n");
        }
        return NULL;
}
 
 
 
void *modify_employee_thread(void *arg)
{
        modify_employee(employees, root);
        return NULL;
}
 
 
 
void *add_employee_thread(void *arg)
{
        add_employee(employees, root);
        return NULL;
}
 
 
 
void *delete_employee_thread(void *arg)
{
        delete_employee(employees, root);
        return NULL;
}
 
 
 
int main()
{
 
        root = json_object_from_file("emp_log.json");  // NULL if file doesn't exist
 
        if(root == NULL)
        {
                root = json_object_new_object();
                employees = json_object_new_array();
                json_object_object_add(root, "employees", employees);
 
                create_employee(employees, 101, "Praneeth", 21, "1234567890",
                                "praneeth@example.com", "456 Elm Street, Springfield, 98765");
		json_object_to_file_ext("emp_log.json", root, JSON_C_TO_STRING_PRETTY);
        }
        else if(!json_object_object_get_ex(root, "employees", &employees))
        {
                employees = json_object_new_array();
                json_object_object_add(root, "employees", employees);
        }
 
        int option = 0, in_id;
 
 
        while(option != 5)
        {
                printf("=====");
                printf("Employee Data Management System");
                printf("=====\n");
 
                printf("Option 1 : Query Employee Data\n");
                printf("Option 2 : Update Employee Data\n");
                printf("Option 3 : Add Employee Data\n");
                printf("Option 4 : Delete Employee Data\n");
                printf("Option 5 : Exit\n");
 
                printf("\nEnter the Option Number :");
                scanf("%d", &option);
 
                switch(option)
                {
                        case 1 :
                                printf("\nQuery employee\n");
                                pthread_t data;
                                if(pthread_create(&data, NULL, get_employee_thread, NULL) != 0)
                                {
                                        printf("Thread creation failed\n");
                                        return 1;
                                }
                                pthread_join(data, NULL);
                                break;
 
                        case 2 :
 
                                printf("\nModify Employee\n");
 
                                pthread_t modify;
 
                                int check_modify = pthread_create(&modify, NULL, modify_employee_thread, NULL);
                                if(check_modify != 0)
                                {
                                        printf("Thread creation failed %s\n", strerror(check_modify));
                                        return 1;
                                }
                                //printf("Thread created\n");
                                pthread_join(modify, NULL);
 
                                break;
 
                        case 3 :
                                printf("\nAdd Employee\n");
 
                                pthread_t add;
 
                                int check_add = pthread_create(&add, NULL, add_employee_thread, NULL);
                                if(check_add != 0)
                                {
                                        printf("Thread creation failed %s\n", strerror(check_add));
                                        return 1;
                                }
                                //printf("Thread created\n");
                                pthread_join(add, NULL);
 
                                break;
 
                        case 4 :
                                printf("\nDelete Employee\n");
 
                                pthread_t delete;
 
                                int check_delete = pthread_create(&delete, NULL, delete_employee_thread, NULL);
                                if(check_delete != 0)
                                {
                                        printf("Thread creation failed %s\n", strerror(check_delete));
                                        return 1;
                                }
                                //printf("Thread created\n");
                                pthread_join(delete, NULL);
 
                                break;
 
                        case 5 :
                                printf("Bye Bye\n");
 
                                break;
                        default :
                                printf("Enter valid Option\n");
                }
        }
        json_object_put(root);
        return 0;
}
 
