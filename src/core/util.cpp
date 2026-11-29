#include "util.h"
#include<iostream>
#include<cstdlib>
using namespace std;
<<<<<<< HEAD

static bool isspacebarchar(char c) {
    return c == ' ' || c == '\t' || c == 'r' || c == '\n' ;  
}


=======
>>>>>>> 78ca07a766797ec1df822c5034ff8a7f6f12e582
int clampInt(int val, int minVal, int maxVal){
    if (val < minVal) return minVal;
    else if (val > maxVal) return maxVal;
    else return val;
}
bool stringEquals(const char* a, const char* b){
   int i = 0;
while (a[i] != '\0' && b[i] != '\0')
{
    if(a[i] == b[i]){
        i++;
    }
    else{
        return false;
    }
    
}

return (a[i] == '\0' && b[i] == '\0');
}


void trimWhitespace(char* str)
{
    int start = 0;
    while (isspacebarchar(str[start]))
    {
        start++;
    }
    int end = start;
    while (str[end] != '\0')
    {
        end++;
    }
    end--;
    while (end >= start && isspacebarchar(str[end]))
    {
        end--;
    }
    int j = 0;
    for (int i = start; i <= end; i++)
    {
        str[j] = str[i];
        j++;
    }
    str[j] = '\0';
}
void printHeader(const char* title){
    for(int i = 1; i <= 40; i++){
        cout<<"=";
    }
    cout<<"\n"<<title<<"\n";
     for(int i = 1; i <= 40; i++){
        cout<<"=";
    }
}
void clearScreen(){
    system("cls");
}