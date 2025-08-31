#include "llist.h"
#include <cstring>
#include <iostream>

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
//  FILE:         llist.cpp
//
//  DESCRIPTION:  This file contains the functions for Project 2, Bank Database, that 
//                will access the databse. In debug mode, the function name and parameters
//                with their values will be printed. 
//
//
*******************************************************************************************/


//***********************************************************
//
//  Function Name: llist()
//
//  Description:   This function works as the constructor
//
//  Parameters:    None
//
//  Return value:  None
//
//***********************************************************/  


llist::llist(){
    start = NULL;
    strncpy(filename, "file.txt", sizeof(filename)-1);
    filename[sizeof(filename) -1] = '\0';

    //DEBUG
    #ifdef DEBUG
        std::cout << "\n-------------------------------\n"
                  << "DEBUG MODE\nCalled LLIST Constructor\n" << std::endl;
    #endif

    readfile();
}


//***********************************************************
//
//  Function Name: llist()
//
//  Description:   This function works as the constructor
//
//  Parameters:    file (char []) : the filename
//
//  Return value:  None
//
//***********************************************************/  

llist::llist(char file[]){
    start = NULL;
    strncpy(filename, file, sizeof(filename) -1);
    filename[sizeof(filename) -1] = '\0';

    //DEBUG
    #ifdef DEBUG
        std::cout << "\n-----------------------------------\n"
                  << "DEBUG MODE\nCalled LLIST Constructor\nParameters- filename: " << file << "\n" << std::endl;
    #endif
    readfile();
}



//***********************************************************
//
//  Function Name: llist()
//
//  Description:   This function works as the constructor
//
//  Parameters:    ls (const llist&) : the list that is 
//                 copying over
//
//  Return value:  None
//
//***********************************************************/  

llist::llist(const llist & ls)
{
    //DEBUG
    #ifdef DEBUG
        std::cout << "\n-----------------------------------\n"
        << "DEBUG MODE\nCalled LLIST Constructor\nParameter Type - llist& " << std::endl;
    #endif

    start = NULL;
    record * curr = ls.start;

    if(curr == NULL)
    {
        start = NULL;
    }
    else
    {
        while(curr != NULL)
        {
            addRecord(curr->accountno, curr->name, curr->address);
            curr = curr->next;
        }
    }

    strncpy(filename, ls.filename, sizeof(filename)-1);
    filename[sizeof(filename)-1] = '\0';

    //DEBUG
    #ifdef DEBUG
        std::cout << "\n-----------------------------------\n" << std::endl;
    #endif
}



//***********************************************************
//
//  Function Name: ~llist()
//
//  Description:   This function works as the deconstructor
//                 It deallocates the records and resets start
//
//  Parameters:    None
//
//  Return value:  None
//
//***********************************************************/  

llist::~llist(){
    //DEBUG
    #ifdef DEBUG
        std::cout << "\n---------------------------------\n" 
                  << "DEBUG MODE\nCalled LLIST Deconstructor\n" << std::endl;
    #endif

    writefile();
    cleanup();
}

//****************************************************************************************
//
//  Function name: writefile
//  
//  DESCRIPTION:   A function that will copy all the records from the list 
//                 into a file.
//                
//  Parameters:   
// 
//
//  Return value:  0 : success
// 
//***************************************************************************************/

int llist::writefile()
{
                 
    int success = -1;
    record * curr;

    std::ofstream file;  //create ofstream object
    file.open(filename);  //open file

    if(file.is_open()) //check if file was opened successfully
    {
        success = 0;
        curr = start;
        while (curr != NULL)
        {
            file << curr->accountno << "\n" 
                 << curr->name << "\n"
                 << curr->address << std::endl;
            curr = curr->next;
        }
        file.close();
    }

    //DEBUG
    #ifdef DEBUG
        std::cout << "---DEBUG MODE---\nCalled writefile " << std::endl;
    #endif

    return success;
}


//****************************************************************************************
//
//  Function name: readfile
//  
//  DESCRIPTION:   A function that will copy all the records from the file into a  
//                 llist.
//                  
//   Parameters:   
//                  
// 
//   Return value:  0 : success
// 
//***************************************************************************************/


int llist::readfile()
{
    //DEBUG
    #ifdef DEBUG
        std::cout << "--DEBUG MODE---\nCalled readfile" << std::endl;
    #endif

    std::string line;
    char name[25];
    char address[45];
    int accNum;
 
    int cont = 1;
    int success = -1;

    std::ifstream file; //create ifstream obj
    file.open(filename); //open file

    if(file.is_open()) // check if file opened successfully
    {
        success = 0;
        while(file >> accNum)
        {
            file.ignore(1000, '\n');  //clear ln after accNum
            
            //get name
            if(std::getline(file, line))
            {
                strncpy(name, line.c_str(), sizeof(name) -1);
                name[sizeof(name) -1] = '\0';
            }
 
            //get address
            address[0] = '\0';
            while(cont == 1 && std::getline(file,line))
            {
                if(line.empty())
                {
                    cont = 0;
                }
                else
                {
                    if(strlen(address) + line.length() + 2 < 45)
                    {
                        strcat(address, line.c_str());
                        strcat(address, "\n");
                    }
                    else
                    {
                        cont = 0;
                    }
                }
            }
            addRecord(accNum, name, address);
            cont = 1;
        }

        file.close();
    }

    #ifdef DEBUG
        std::cout << "------------------------------\n" <<std::endl;
    #endif

    return success;
}


//****************************************************************************************
//
//  Function name: cleanup
//  
//  DESCRIPTION:   A function that will deallocate all the reserved spaces in heap and  
//                 assign null to start
//                
//  Parameters:    none
// 
//  Return value:  void
//
//***************************************************************************************/

void llist::cleanup()
{
   //DEBUG
   #ifdef DEBUG
       std::cout << "\n---DEBUG MODE---\nCalled cleanup\n-------------------------------\n" << std::endl;
   #endif

   record * curr;
   record * next;

   curr = start;
   while(curr != NULL)
   {
       next = curr->next;
       delete(curr);
       curr = next;
   }
   start = NULL;
}




//************************************************************
//
//  Function Name: operator<<
//
//  Description:   This function will allow for a lists record
//                 to all be printed
//
//  Parameters:    os (std::ostream&) : where the output is 
//                                      printed
//                 ls (const llist&)  : the list that will be
//                                      printed
//
//   Return Value : ostream&
//
//*************************************************************/
   

std::ostream& operator<<(std::ostream& os, const llist& ls)
{
    //DEBUG
    #ifdef DEBUG
        os << "++\n---DEBUG MODE---\nCalled operator<<" << std::endl;
    #endif

    record * curr = ls.start;
    
    if(curr == NULL)
    {
        os << "No records. List is empty" << std::endl;
    }
    else
    {
        os << "\nAll Records--" << std::endl;
        while (curr != NULL)
        {
            os << "Account no: " << curr->accountno
                    << "\nName: " << curr->name
                    << "\nAddress: " << curr->address << std::endl;
            curr = curr->next;
        }
    }

    //DEBUG
    #ifdef DEBUG
        os << "++" << std::endl;
    #endif
    return os;
}



//***************************************************************************
//
//  Function Name: operator=
//
//  Description:   This function copies all records from ls to the this llist
//
//  Parameters:    ls (const llist&) : the list we copy from
//
//  Return Value:  *this
//
//***************************************************************************/

llist& llist::operator=(const llist& ls)
{
    //DEBUG
    #ifdef DEBUG
        std::cout << "++\n---DEBUG MODE---\nCalled operator=" << std::endl;
    #endif

    record * curr = ls.start;
    
    if(this != &ls)
    {
        while(curr != NULL)
        {
            addRecord(curr->accountno, curr->name, curr->address);
            curr = curr->next;
        }
    }


    //DEBUG
    #ifdef DEBUG
        std::cout << "++\n" << std::endl;
    #endif
    return * this;
}



/****************************************************************************************
//
//  Function name: addRecord
// 
//  DESCRIPTION:   Will create a new record in database for this account.
// 
//  Parameters:    accNum(int):                  contains the account number
//                 name(char[]):                 contains the name of the account holder
//                 address(char[]):              contains the account holders mailing address
//
//  Return value:  0 : success
//
***************************************************************************************/

int llist::addRecord(int accNum, char name[], char address[]){

    record * temp;
    record * curr;
    record * prev;
    int success;

    temp = new record;
    success = 1;

    temp->accountno = accNum;
    strcpy(temp->name, name);
    strcpy(temp->address, address);
    temp->next = NULL;

    if(start == NULL){
        start = temp;
        success = 0;
    }
    else
    {
        curr = start;
        prev = NULL;

        while(success == 1 && curr != NULL)
        {
            if(accNum == curr->accountno)
            {
                success = -1;  /*account numbers should not match*/
            }
            else if(accNum < curr->accountno) /*when find spot for record */
            {
                if(prev == NULL) /*check if this is the first record */
                {
                    start = temp;
                }
                else
                {
                    prev->next = temp;
                }
                temp->next = curr;
                success = 0;
            }
            prev = curr;
            curr = curr->next;
        }
        
        if(success == 1 && curr == NULL) /*check if looped through entire list and didn't find accNum less than */
        {
            if(accNum > prev->accountno) /*check if the num is the last accoutno in list */
            {
                prev->next = temp;
                success = 0;
            }
        }
    }


    //DEBUG 
    #ifdef DEBUG
        std::cout << "\n---DEBUG MODE---"
                  << "\nCalled addRecord"
                  << "\nParameters- AccNum: "
                  << accNum
                  << " Name: " << name
                  << " Address: " << address << std::endl;
    #endif

    return success;
}



/**************************************************************************************
//
//  Function name: findRecord
//  
//  DESCRIPTION:   This function will locate a account record and print its information
//  
//  Parameters:    accNum (int):        contains which account number to bring up 
//                                      specifically
//
//  Return value:  0 : success
//
**************************************************************************************/

int llist::findRecord(int num)
{
    int found = -1;
    record * curr = start;

    while(curr != NULL && found == -1)
    {
        if(curr->accountno == num)
        {
            std::cout << "\nRecord Info--" << std::endl;
            std::cout << "Account no: " << curr->accountno
                      << " Name: " << curr->name
                      << " Address: " << curr->address << std::endl;
            found = 0;
        }
        curr = curr->next;
    }

    //DEBUG
    #ifdef DEBUG
        std::cout << "--DEBUG MODE--\nCalled findRecord\naccNum: " 
                  << num << std::endl;
    #endif

    return found;
}



/****************************************************************************************
//
//  Function name: printAllRecords
//   
//  DESCRIPTION:   Will print the records in the databse
//  
//  Parameters:    None
//
//  Return value:  none (void)
//  
***************************************************************************************/

void llist::printAllRecords(){

    record * curr = start;

    if(curr == NULL)
    {
        std::cout << "No records. List is empty" << std::endl;
    }
    else
    {
        std::cout << "\nAll Records--" << std::endl;
        while(curr != NULL)
        {
            std::cout << "Account no: " << curr->accountno 
                      << " Name: " << curr->name 
                      << " Address: " << curr->address << std::endl;
            curr = curr->next;
        }
    }

    //DEBUG
    #ifdef DEBUG
        std::cout << "---DEBUG MODE---\nCalled printAllRecords" << std::endl;
    #endif

}


/************************************************************************************
//
//  Function name: deleteRecord
//  
//  DESCRIPTION:   Will delete the specified record.
//  
//  Parameters     accNum(int):                  contains account number
//  
//  Return value:  0 : success
//
*************************************************************************************/

int llist::deleteRecord(int num)
{
    int found = -1;
    record * curr;
    record * prev;

    curr = start;
    prev = NULL;
    while(curr != NULL && found == -1)
    {
        if(curr->accountno == num)
        {
            if(prev == NULL) /*if deleting first record*/
            {
                start = curr->next;
            }
            else
            {
                prev->next = curr->next;
            }
            delete(curr);
            found = 0;
        }
        prev = curr;
        curr = curr->next;
    }

    //DEBUG
    #ifdef DEBUG
        std::cout << "---DEBUG MODE---\nCalled deleteRecord\nParameters: AccNum- " << num << std::endl;
    #endif

    return found;
}

