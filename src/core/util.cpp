#include "util.h"
#include<cctype>
#include<cstring>
#include<iostream>
#include<cstdlib>
using namespace std;
    int clampInt(int val, int minVal, int maxVal)
    {
      if(val < minVal)
       return minVal;
      else if(val > maxVal)
       return maxVal;
       else 
      return val;
    }
    void trimWhitespace(char* str)
    {
        int start = 0;
        while(str[start] != '\0' && isspace((unsigned char)str[start]))
            {
              start++;
            }
        if(str[start]=='\0')
        {
          str[0] = '\0';
            return;
        }
        int end = strlen(str) - 1;
        while (end >= start && isspace((unsigned char)str[end]))
            {
                end--;
            }
        int j=0;
        for(int i = start ; i<= end; i++)
            {
              str[j]=str[i];
                j++;
            }
          str[j]='\0';
    }
bool stringEquals(const char* a, const char* b)
{
  int i = 0;
    while(a[i]!='\0' && b[i] != '\0')
        {
          if(a[i] != b[i])
              return false;
            i++;
        }
    if(a[i]=='\0' && b[i]=='\0')
        return true;
    else 
        return false;
}
void printHeader(const char* title)
{
   cout<<"================================="<<endl;
   cout<<"           "<<title<<endl;
   cout<<"================================="<<endl;
}
void clearScreen()
{ 
system("cls");
}


