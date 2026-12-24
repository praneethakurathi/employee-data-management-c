#ifndef EMPLOYEE_H
#define EMPLOYEE_H
 
#include<json-c/json.h>
 
//it returns '1' when the number is valid and '0' when number is invaild
int mobile_validation(char *ch);
 
//on success it returns '1' and on failure it returns '0'
int name_validation(char *name);
 
//returns '1' if the entered id is found, returns '0' if not found
int id_validation(json_object *employees, int in_id);
 
void create_employee(json_object *employees, int id, char *name, int age, char *mobile, char *email, char *addr);
 
int get_employee_data(json_object *employees, int in_id);
 
int modify_employee(json_object *employees, json_object *root);
 
int add_employee(json_object *employees, json_object *root);
 
void delete_employee(json_object *employees, json_object *root);
 
#endif
 
