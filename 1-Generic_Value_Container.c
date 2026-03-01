#include <stdio.h>

typedef union
    {
        int i_type;
        float f_type;
        char c_type;
    }types_union;

typedef enum
    {
        type_int,
        type_float,
        type_char,
    }types_enum;

typedef struct
    {
        types_enum te;
        types_union tu;
    }types_struct;

void print_data_type(types_struct *ts);

int main(void)
{
    types_struct value;

    value.te = type_int;
    value.tu.i_type = 50;
    
    print_data_type(&value);

    return (0);
}

void print_data_type(types_struct *ts)
{
    switch(ts->te)
    {
        case type_int:
            printf("data type int");
            break;
        
        case type_float:
            printf("data type float");
            break;
        
        case type_char:
            printf("data type char");
            break;
        
        default:
            printf("unknown data type");
            break;
    }
}
