#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include"employee.h"
 
//used only by the functions in this file
json_object *id, *details, *contact;
json_object *name, *age, *mobile, *email, *addr;
 
 
//it returns '1' when the number is valid and '0' when number is invaild
int mobile_validation(char *ch)
{
        int i = 0;
        if(strlen(ch) != 10)
                return 0;
 
        while(ch[i] != '\0')
        {
                if(ch[i] < '0' || ch[i] > '9') //comparing with ASCII values
                        return 0;
                i++;
        }
        return 1;
}
 
 
 
 
//on success it returns '1' and on failure it returns '0'
int name_validation(char *name)
{
        for(int i = 0; name[i] != '\0'; i++)
        {
                if(!isalpha(name[i]) && name[i] != ' ')
                        return 0;  // bad character rejected
        }
        return 1;  // every character passed
}
 
 
 
 
//returns '1' if the entered id is found, returns '0' if not found
int id_validation(json_object *employees, int in_id)
{
        int n = json_object_array_length(employees);
 
        for(int i = 0; i < n; i++)
        {
                json_object *emp = json_object_array_get_idx(employees, i);
 
                //json_bool json_object_object_get_ex(json_object *obj, const char *key, json_object **value);
                //It looks up a key inside a JSON object and gives you the value stored under it.
                json_object_object_get_ex(emp, "id", &id);
                json_object_object_get_ex(emp, "emp_details", &details);
 
                json_object_object_get_ex(details, "name", &name);
                json_object_object_get_ex(details, "age", &age);
                json_object_object_get_ex(details, "contact_details", &contact);
 
                json_object_object_get_ex(contact, "mobile", &mobile);
                json_object_object_get_ex(contact, "email", &email);
                json_object_object_get_ex(contact, "address", &addr);
 
 
                if(in_id > 0 && in_id == json_object_get_int(id))
                        return 1;
        }
        return 0;
}
 
 
 
 
 
 
void create_employee(json_object *employees, int id, char *name, int age, char *mobile, char *email, char *addr)
{
        json_object *employee = json_object_new_object();
        json_object *emp_details = json_object_new_object();
        json_object *contact_details = json_object_new_object();
 
        json_object_object_add(employee, "id", json_object_new_int(id));
        json_object_object_add(emp_details, "name", json_object_new_string(name));
        json_object_object_add(emp_details, "age", json_object_new_int(age));
        json_object_object_add(employee, "emp_details", emp_details);
 
        json_object_object_add(contact_details, "mobile", json_object_new_string(mobile));
        json_object_object_add(contact_details, "email", json_object_new_string(email));
        json_object_object_add(contact_details, "address", json_object_new_string(addr));
        json_object_object_add(emp_details, "contact_details", contact_details);
 
        //json_object_array_add(des, src)
        json_object_array_add(employees, employee);
}
 
 
 
 
 
 
int get_employee_data(json_object *employees, int in_id)
{
 
        if(id_validation(employees, in_id) == 1)
        {
                printf("------------------------------\n");
                printf("Employee ID : %d\n", json_object_get_int(id));
                printf("Name : %s\n", json_object_get_string(name));
                printf("Mobile Number : %s\n", json_object_get_string(mobile));
                printf("Email : %s\n", json_object_get_string(email));
                printf("Age : %d\n", json_object_get_int(age));
                printf("Address : %s\n", json_object_get_string(addr));
                printf("------------------------------\n");
                printf("\n");
 
                return 1;
        }
 
        return 0;
}
 
 
 
 
 
 
int modify_employee(json_object *employees, json_object *root)
{
        char ch, new_addr[100], in_mobile[11];
        int n = json_object_array_length(employees), f = 0;
 
        int id_found = 0, in_id;
 
        printf("Enter employee id : ");
        scanf("%d", &in_id);
        while(!id_found)
        {
                if(id_validation(employees, in_id) == 1)
                {
                        id_found = 1;
                        break;
                }
                else
                {
                        printf("ID not found\n");
                        printf("Enter valid ID : ");
                        scanf("%d", &in_id);
                }
        }
 
        printf("\nOnly Contact number and Address can be changed\n");
        do
        {
                //mobile number validation
                printf("Enter NEW mobile number : ");
                scanf("%s", in_mobile);
 
                while(!f)
                {
                        if(mobile_validation(in_mobile) == 0)
                        {
                                printf("Enter vaild mobile number (10 digits) :\n");
                                scanf("%s", in_mobile);
                                int len=strlen(in_mobile);
                                in_mobile[len]='\0';
                        }
                        else{
                                f = 1;
                                break;
                        }
                }
 
                //new address
 
                printf("Enter NEW address : ");
                scanf("%s", new_addr);
 
                get_employee_data(employees, in_id); //printing details
 
                printf("To proceed Enter Y/N/E : ");
                scanf(" %c", &ch);
 
        }while(ch == 'N' || ch == 'n');
 
        if(ch == 'y' || ch == 'Y')
        {
                json_object_object_add(contact, "mobile", json_object_new_string(in_mobile));
                json_object_object_add(contact, "address", json_object_new_string(new_addr));
                json_object_to_file_ext("emp_log.json", root, JSON_C_TO_STRING_PRETTY);
                printf("updated\n");
        }
}
 
 
 
 
 
 
 
int add_employee(json_object *employees, json_object *root)
{
        int n = json_object_array_length(employees);
        int new_id, new_age, found  = 0;
        char new_addr[100], new_name[50], new_mobile[11], ch;
 
        printf("Enter employee ID : ");
        scanf("%d", &new_id);
//      new_id = read_rfid();
        while(!found)
        {
                for(int i = 0; i < n; i++)
                {
                        json_object *add = json_object_array_get_idx(employees, i);
                        json_object_object_get_ex(add, "id", &id);
 
                        //ID validation
                        if(new_id != json_object_get_int(id))
                        {
                                found = 1;
                        }
                        else
                        {
                                printf("The employee ID already exists \n");
                                printf("Enter NEW employee ID : ");
                                scanf("%d", &new_id);
                        }
                }
        }
 
        found = 0;
 
        printf("Enter NEW employee Name : ");
        scanf("%s", new_name);
 
        while(!found)
        {
                //NAME validation
                if((name_validation(new_name)) == 0) //this will be TRUE when user input name is invaild
                {
                        printf("Invalid name\n");
                        printf("Enter proper name : ");
                        scanf("%s", new_name);
                }
                else
                        found = 1;
        }
 
        found = 0;
 
        printf("Enter NEW employee mobile number : ");
        scanf("%s", new_mobile);
        while(!found)
        {
                //MOBILE validation
                if((mobile_validation(new_mobile)) == 0)
                {
                        printf("Invalid phone number \n");
                        printf("Enter valid mobile number : ");
                        scanf("%s", new_mobile);
                }
                else
                        found = 1;
        }
 
        found = 0;
        printf("Enter NEW age : ");
 
        while(!found)
        {
                //AGE validation
                if(scanf("%d", &new_age) != 1)
                {
                        printf("Invalid age\n");
                        printf("Enter a vaild age (number) : ");
                        while(getchar() != '\n');
                }
                else if(new_age < 18 || new_age > 100)
                {
                        printf("Invalid age\n");
                        printf("Enter valid age (between 18 and 100) : ");
                }
                else
                        found = 1;
        }
 
        printf("Enter NEW employee address : ");
        scanf("%s", new_addr);
 
//      create_employee(employees, new_id, new_name, new_age, new_mobile, "name@gmail.com", new_addr);
//      json_object_to_file_ext("emp_log.json", root, JSON_C_TO_STRING_PRETTY);
 
        get_employee_data(employees, new_id);
 
        printf("To proceed enter Y/N/E : ");
        scanf(" %c", &ch);
 
        if(ch == 'n' || ch == 'N')
        {
                printf("Enter ID again : ");
                scanf("%d", &new_id);
 
                while(!found)
                {
                        for(int i = 0; i < n; i++)
                        {
                                json_object *a = json_object_array_get_idx(employees, i);
                                json_object_object_get_ex(a, "id", &id);
 
                                if(new_id != json_object_get_int(id))
                                {
                                        found = 1;
                                }
                                else
                                {
                                        printf("ID already Exists\n");
                                        printf("Enter ID again : ");
                                        scanf("%d", &new_id);
                                }
                        }
                }
 
                found = 0;
 
                printf("Enter NAME again : ");
                scanf("%s", new_name);
 
                while(!found)
                {
                        if(name_validation(new_name) == 0)
                        {
                                printf("Invalid name\n");
                                printf("Enter valid(letters only) name :");
                                scanf("%s", new_name);
                        }
                        else
                                found = 1;
                }
 
                found = 0;
 
                printf("Enter MOBILE number again : ");
                scanf("%s", new_mobile);
 
                while(!found)
                {
                        if(mobile_validation(new_mobile) == 0)
                        {
                                printf("Invalid phone number\n");
                                printf("Enter valid(only numbers) phone number : ");
                                scanf("%s", new_mobile);
                        }
                        else
                                found = 1;
                }
 
                printf("Enter ADDRESS again : ");
                scanf("%s", new_addr);
 
                create_employee(employees, new_id, new_name, new_age, new_mobile, "name@gmail.com", new_addr);
                json_object_to_file_ext("emp_log.json", root, JSON_C_TO_STRING_PRETTY);
 
                printf("Employee Added\n");
        }
        else if(ch == 'y' || ch == 'Y')
        {
                create_employee(employees, new_id, new_name, new_age, new_mobile, "name@gmail.com", new_addr);
                json_object_to_file_ext("emp_log.json", root, JSON_C_TO_STRING_PRETTY);
 
                printf("Employee Added\n");
        }
        else
                return 0;
}
 
 
 
 
 
 
void delete_employee(json_object *employees, json_object *root)
{
        int del_id, found = 0;
        char ch;
        int n = json_object_array_length(employees);
 
        printf("Enter Employee ID : ");
        scanf("%d", &del_id);
 
        while(!found)
        {
                if(id_validation(employees, del_id) == 1)
                        found = 1;
                else
                {
                        printf("Invalid ID\n");
                        printf("Enter valid ID : ");
                        scanf("%d", &del_id);
                }
        }
 
        //print employee details
        get_employee_data(employees, del_id);
 
        printf("Are you sure to delete employee details \n");
        printf("To proceed enter Y/N : ");
        scanf(" %c", &ch);
 
        if(ch == 'y' || ch == 'Y')
        {
                for(int i = 0; i < n; i++)
                {
                        json_object *emp = json_object_array_get_idx(employees, i);
                        json_object_object_get_ex(emp, "id", &id);
 
                        if(del_id == json_object_get_int(id))
                        {
                                json_object_array_del_idx(employees, i, 1);
                                json_object_to_file_ext("emp_log.json", root, JSON_C_TO_STRING_PRETTY);
                                printf("The employee details for employee ID %d have been deleted\n", del_id);
                                break;
                        }
                }
        }
}
 
 
/*int read_rfid()
{
 
        int rfid;
        rfid = rfid_main();
        printf("%d",rfid);
        printf("Received RFID %d\n",rfid);
        return rfid;
}*/
 
