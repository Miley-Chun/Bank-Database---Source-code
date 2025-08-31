/*******************************************************************************************
//
//
//  NAME:         Miley Chun
//
//  HOMEWORK:     Project 2
//
//  CLASS:        ICS 212
//
//  INSTRUCTOR:   Ravi Narayan
//
//  DATE:         April 26, 2025
//
//  FILE:         user_interface.cpp
//
//  DESCRIPTION:  This file contains the user interface for Project 2, Bank Database
//
//
*******************************************************************************************/

#include "llist.h"
#include "record.h"
#include <iostream>
#include <cstring>

int getAccNum();
void getAddress(char address[], int max);

int main()
{
    int cont = 1;
    std::string choice[5] = {"add", "delete", "find", "printall", "quit"};
    int pick = -1;
    int i;

    int accNum;
    char name[25];
    char address[45];
    std::string str;
    llist ls;

    std::cout << "\nWelcome to the Bank Database" << std::endl;

    while(cont == 1)
    {

        std::cout << "\nYou have the option to choose the following: " 
                  << "\nadd: Add a new record in the database "
                  << "\nprintall: Print all records in the database"
                  << "\nfind: Find record(s) with a specified account #"
                  << "\ndelete: Delete existing record(s) with a specified account #"
                  << "\nquit: Quit the program\n" << std::endl;

        std::getline(std::cin, str);
 
        pick = -1; //reset pick

        for(i = 0; i < 5; i++)
        {
            if(!str.empty() && str == choice[i].substr(0,str.size())) 
            {
                pick = i;
            }
        }

        if(pick == 0)
        {
            accNum = getAccNum();
            std::cin.ignore(1000, '\n'); // <<< flush leftover newline
            std::cout << "\nEnter your name." << std::endl;
            std::cin.getline(name, 25);
            getAddress(address, 45);

            std::cout << "\n=========================================\n"
                      << "Adding new Record..." << std::endl;
            if(ls.addRecord(accNum, name, address) == -1)
            {
                std::cout << "\nRecord could not be created. Account already exists. " << std::endl;
            }
            else
            {
                std::cout << "\nRecord added SUCCESSFULLY. " << std::endl;
            }
            std::cout << "===============================================" << std::endl;

        }
        else if(pick == 1)
        {
            accNum = getAccNum();
            std::cin.ignore(1000, '\n');


            std::cout << "\n=========================================\n"
                      << "Deleting Record..." << std::endl;
            if(ls.deleteRecord(accNum) == -1)
            {
                std::cout << "\nRecord NOT Found." << std::endl;
            }
            else
            {
                std::cout << "\nRecord deleted SUCCESSFULLY. " << std::endl;
            }
            std::cout << "===============================================" << std::endl;

        }
        else if(pick == 2)
        {
            accNum = getAccNum();
            std::cin.ignore(1000, '\n');

            std::cout << "\n==============================================\n"
                      << "Finding Record..." << std::endl;

            if(ls.findRecord(accNum) == -1)
            {
                std::cout << "\nRecord NOT Found." << std::endl;
            }
            else
            {
                std::cout << "\nRecord found  SUCCESSFULLY. " << std::endl;
            }
            std::cout << "===============================================" << std::endl;

        }
        else if(pick == 3)
        {
            std::cout << "\n==============================================\n"
                      << "Printing Records..." << std::endl;
            ls.printAllRecords();
            std::cout << "===============================================" << std::endl;

        }
        else if(pick == 4)
        {
            std::cout << "Exiting the Bank Database." << std::endl;
            cont = 0;
        }
        else
        {
            std::cout << "ERROR: Please enter a valid menu option" << std::endl;
        }
 
    }

    return 0;
}


//****************************************************************************************
//
//  Function name: getAccNum
//
//  DESCRIPTION:   A userinterface function. Loops while asking the user for a positive
//                 number. If it is not a positive number the function will print an 
//                 error and ask for a valid input
//                 
//
//  Parameters:    none
//
//  Return value:  will return a positive number from user input
// 
//***************************************************************************************/


int getAccNum()
{
    int num;
    bool result;
    int cont = 1;
    std::cout << "\nPlease enter your desired account number. (Must be a number greater than 0) " << std::endl;

    while(cont == 1)
    {
        std::cin >> num;
        result = std::cin.fail();

        if(!result && num > 0)
        {
            cont = 0;
        }
        else
        {
            std::cin.clear();              /*clear error state */
            std::cin.ignore(1000, '\n');   /*discard invalid input */
            std::cout << "ERROR: Please enter a positive number. " << std::endl;
        }
    }
    return num;
}


//****************************************************************************************
//
//  Function name: getAddress
//
//  DESCRIPTION:   A function that interacts with the user. Asks the user to provide a
//                 mailing address. Accepts input that can be more than one line. Hiting
//                 enter twice signals the end of the address. 
//    
//  Parameters:    address(string &): contains the reference to the string that holds the
//                                  mailing address
//
//  Return value:  none(void)
//
//***************************************************************************************/

void getAddress(char address[], int max)
{
    std::string buffer;
    address[0] = '\0';
    int cont = 1;

    std::cout << "\nEnter your mailing address. To signal the end of your address, press <enter> twice in a row." <<std::endl;

    while(cont == 1 && std::getline(std::cin, buffer))
    {
        if(buffer.empty())
        {
            cont = 0;
        }
        else
        {
            if(strlen(address) + buffer.length() + 2 < (size_t)max)
            {
                strcat(address, buffer.c_str());
                strcat(address, "\n");
            }
            else
            {
                std::cout << "WARNING: Address too long. Some input was cut off.\n";
                cont = 0;
            }  
        }
    }

}










