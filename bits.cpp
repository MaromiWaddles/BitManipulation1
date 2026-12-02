#include <cstdio>
#include <vector>
#include <iostream>
#include <math.h>
#include <cstring>
#include <bitset>
#include <cstdint>
#include <bits/stdc++.h>
#include <chrono>

//The goal here is to create a function that can quickly assign 
//a sign to a random float randomy. Put another way, we get a random
//float and our goal is to randomly and quickly set it as + or -
//manipulation: 
/*
    We can apply probability to get this done.
    *Note* This only works if our floats are random; 
    otherwise, the probability strategy will fail and all floats 
    will be assigned the same value. 

    With random floats we can image the entire 32 string as a 
    random assortment of 0s and 1s. There's more to it given the actual
    layout of a float, but for our purposes this is fine. 

    We notice that each bit is randomly assigned (in theory), so we 
    can take the last bit of the float and use that to determine if the 
    float will be positive or negative. We don't change the float, just 
    use its last bit. 

    We create a mask to get the value of the last bit, then we shift that 
    up to the 32nd slot and XOR it with the original float. XOR will return 0 
    if both bits are the same, and 1 if both bits are different. 
    We have a 1/2 chance of getting a 0 or 1 for either bit. With some 
    basic probability we can determine the probability of getting a 1 or 0 after 
    applying XOR: 

        For 1: 1/2*1/2 + 1/2*1/2
        For 0: ^ The exact same equation
        
        Why? Let's just examine the probability of getting 0 at the end of the XOR: 
        The probability of both bits being 1 is just the probability of 2 coin flips. 
        This is just 1/2*1/2, but then you also add the probability of both being 0. 
        Again 1/2*1/2. Therefore you get 1/2*1/2 + 1/2*1/2 = 1/2. You can do the same 
        for finding the probability of getting 1, or just recognize that probabilities
        must sum to 1 => 1/2 for the probability of getting 1. 

    Theory done, let's apply and see the results. 
*/



//Used just to generate random floats
float randomFloat()
{
    return (float)(rand()) / (float)(rand());
}


//Just to enter a user assigned float
//Not that it really matters for this code; don't know why I bothered
void enterNumber(float &nefariousNumber){
    char sinfulString[200]; 
    printf("Please type in a number:\n"); 
    int cursedCount = 0; 
    bool barbaricBoolean = true; 
    while(barbaricBoolean){
        cursedCount = 0; 
        barbaricBoolean = false; 
        if(scanf("%199s", sinfulString)){
            for(int i = 0; i < strlen(sinfulString); i++){
                //If the character is not . or number, then tell the user this is invalid
                if(((48 > sinfulString[i]) && !(sinfulString[i] == 46)) || (sinfulString[i] > 57)){
                    printf("Invalid input. Can't have letters...\n");
                    barbaricBoolean = true; 
                    break; 
                }
                if(sinfulString[i] == 46){
                    cursedCount++; 
                    if(cursedCount>1){
                        printf("Invalid input. There's more than 1 decimal...\n"); 
                        barbaricBoolean = true; 
                        break; 
                    }
                }
            }
        } else {barbaricBoolean=true;}
        //clear buffer just in case
        while(getchar()!='\n'){
        }
    }
    nefariousNumber = std::stof(sinfulString); 
}

//Used just to enter floats, but not really needed in this code. 
//This was just so I could mess around with things when trying to implement it. 
void enterFloat(float &num){
    printf("Please type in a float:\n"); 
    while(1){ 
        if(scanf("%f", &num)!=1){
            printf("Invalid, try again\n");
            //Gets all the characters until \n is hit
            //This essentially gets rid of all the stuff in the buffer
            //so that the program doesn't loop when an invalid input 
            //is entered. 
            while(getchar()!='\n'){
            }
        } else {
            break; 
        }
    }
    printf("Thank you...\n"); 
}


//Union used in order to do bit manipulation on the float
typedef union {
    unsigned i; 
    float f; 
} exposedFloat;


//Here is the implementation of the theory
//Creates a mask for the last bit, shifts it up to the 
//first bit, then applies XOR
unsigned randNeg(unsigned a){
    return a ^ ((a & 1u) << 31);
}


//This just uses the function and shows you an output so you can see how
//the bits change. Takes a count so we can see how random the final 
//function really is
unsigned randNegFloat(unsigned f, int &c) {
    uint32_t bits1;
    memcpy(&bits1, &f, sizeof(f));
    if(c==0){
        std::cout << "Beastly bits: "<< std::bitset<32>(bits1) << std::endl;
    }
    unsigned nf = randNeg(f);
    uint32_t bits2;
    memcpy(&bits2, &nf, sizeof(nf));
    if(c==0){
        std::cout << "Beastly bits: "<< std::bitset<32>(bits2) << std::endl;
        c++; //Just cause I was too lazy to think of another way to print once. 
        //It won't really effect the final ratio, especially if you change it to something greater than 10,000
    }
    if(bits1 != bits2){
        c++;
    }
    return nf;
}


//Put it all together and test the randomness and speed compared to
//A more basic approach. 
int main(){
    const int NUMOFLOOPS = 1000000; 
    const int RATIOLOOPS = 1000000; 
    exposedFloat num; 
    int count = 0; 
    srand(time(0));

    enterNumber(num.f); 
    printf("Float received: %f\nNow changing float\n", num.f); 
    num.i *= 3284157443u; 
    //We just shuffle around to get a more random float than what was originally entered
    //Eventually this will be for perlin noise generation and part of the hashing
    //function looks like this. 
    num.i = num.i << 16 | num.i >> 16; 
    float start = num.f; 
    
    num.i = randNegFloat(num.i, count);
    printf("Fiendish Float: %f\n", start); 
    printf("Fiendish Float: %f\n", num.f); 

    //First loop to find out how random the method is
    int z = 0; 
    while(z < RATIOLOOPS){
        num.f = randomFloat(); 
        num.i = num.i << 16 | num.i >> 16; 
        num.i = randNegFloat(num.i, count);
        z++;
    }

    float rat = (float)count/(z+1); 
    printf("Number of changes: %d\nNumber of sames: %d\nRatio: %f\n", count, (z+1)-count, rat);

    //Next two loops test the speed of the new method vs the basic one
    z = 0;
    auto start1 = std::chrono::high_resolution_clock::now();
    while(z < NUMOFLOOPS){
        num.f = randomFloat(); 
        num.i = num.i << 16 | num.i >> 16; 
        num.i = randNeg(num.i);
        z++;
    }
    auto end1 = std::chrono::high_resolution_clock::now();


    int randomInt = 0; 
    z = 0; 
    auto start2 = std::chrono::high_resolution_clock::now();
    while(z < NUMOFLOOPS){
        num.f = randomFloat(); 
        num.i = num.i << 16 | num.i >> 16; 
        randomInt = rand()%2; 
        if(randomInt == 1){
            num.f = -num.f; 
        }
        z++;
    }
    auto end2 = std::chrono::high_resolution_clock::now();

    auto duration1 = std::chrono::duration_cast<std::chrono::microseconds>(end1 - start1);
    auto duration2 = std::chrono::duration_cast<std::chrono::microseconds>(end2 - start2);

    double seconds1 = duration1.count() / 1e6;
    double seconds2 = duration2.count() / 1e6;



    printf("Bit Manipulation Speed: %lf\n", seconds1);
    printf("Basic Speed: %lf\n", seconds2);
    return 0; 
}

//Ultimately, after running a few times it seems that it is not perfectly 
//random. It seems to settle at a ratio of around 49.85, but it cuts the 
//time down by around 30%. Good enough for my needs, but not perfect. 
//This will be put to use in a perlin noise generator for animations, so
//a little imperfection in the randomness of the sign of the vectors is 
//probably worth it for the speed advantage. 