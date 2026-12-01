#pragma once
#include"map.h"
#include "graph.h"

int findWeight(char source, char destination);

inline void mapToGraph(Map m, char character, Graph<char>* g) {//The map is our blueprint, the character will determine the next function to call for edge weights,
    //and the graph is the final output.
/*
    Monkey: M
    Bird: B
    Fish: F
    Frog: G

    '^' = high mountain
    ' ' = plain
    '"' = forest
    '.' = desert
    '~' = ocean
*/
//We could make this an independant function that simply returns the array of weights

//Basic order of events
//Figure out what all the weights should be based on the character
//Insert all the map tiles to the graph
//connect all the graph nodes with the appropiate weights
 
//Fill in default values and replace later if needed
//From mountains to x
    cout << "Print the map real quick" << endl;
    m.print();
    cout << endl;
    cout << "before xToY" << endl;
    Array<int> weights;//Size 24, 5 options for the 5 terrains, 0-24 = 25
    //pointers that the values can be modified

    int MToM = 2;
    int MToP = 1;
    int MToF = 1;
    int MToD = 1;
    int MToO = 10;

    //From plains to x
    int PToM = 5;
    int PToP = 1;
    int PToF = 3;
    int PToD = 2;
    int PToO = 2;

    //From forests to x
    int FToM = 6;
    int FToP = 2;
    int FToF = 3;
    int FToD = 2;
    int FToO = 5;

    //From deserts to x
    int DToM = 10;
    int DToP = 2;
    int DToF = 3;
    int DToD = 2;
    int DToO = 3;

    //From oceans to x
    int OToM = 10;
    int OToP = 3;
    int OToF = 3;
    int OToD = 3;
    int OToO = 1;

    if (character == 'M') {//The monkey who can just walk and not go in the water or cross the high mountains
        //For the cannot parts we'll just jack up the edge weights to an extreme amount like 1000 and then make it so that if a path costs over 1000 it "doesn't exist"
        //From mountains to x
        MToM = 1000;
        MToP = 1000;
        MToF = 1000;
        MToD = 1000;
        MToO = 1000;

        //From plains to x
        PToM = 1000;
        PToO = 1000;

        //From forests to x
        FToM = 1000;
        FToO = 1000;

        //From deserts to x
        DToM = 1000;
        DToO = 1000;

        //From oceans to x
        OToM = 1000;
        OToP = 1000;
        OToF = 1000;
        OToD = 1000;
        OToO = 1000;

    }
    else if (character == 'B') {//The bird that can fly over mountains but that cannot go in the desert (Should we reduce mountain cost?)
        //For the cannot parts we'll just jack up the edge weights to an extreme amount like 1000
 //From mountains to x
        MToD = 1000;

        //From plains to x
        PToD = 1000;

        //From forests to x
        FToD = 1000;

        //From deserts to x
        DToM = 1000;
        DToP = 1000;
        DToF = 1000;
        DToD = 1000;
        DToO = 1000;

        //From oceans to x
        OToD = 1000;

    }
    else if (character == 'F') {//The fish that must stay in the water
        //For the cannot parts we'll just jack up the edge weights to an extreme amount like 1000
//From mountains to x
        MToM = 1000;
        MToP = 1000;
        MToF = 1000;
        MToD = 1000;
        MToO = 1000;

        //From plains to x
        PToM = 1000;
        PToP = 1000;
        PToF = 1000;
        PToD = 1000;
        PToO = 1000;

        //From forests to x
        FToM = 1000;
        FToP = 1000;
        FToF = 1000;
        FToD = 1000;
        FToO = 1000;

        //From deserts to x
        DToM = 1000;
        DToP = 1000;
        DToF = 1000;
        DToD = 1000;
        DToO = 1000;

        //From oceans to x
        OToM = 1000;
        OToP = 1000;
        OToF = 1000;
        OToD = 1000;
        //Ocean to ocean is the only thing you shouldn't change

    }
    else if (character == 'G') {//The frog that can go everywhere except in the mountains and the desert.
        //For the cannot parts we'll just jack up the edge weights to an extreme amount like 1000
//From mountains to x
        MToM = 1000;
        MToP = 1000;
        MToF = 1000;
        MToD = 1000;
        MToO = 1000;

        //From plains to x
        PToM = 1000;
        PToD = 1000;

        //From forests to x
        FToM = 1000;
        FToD = 1000;

        //From deserts to x
        DToM = 1000;
        DToP = 1000;
        DToF = 1000;
        DToD = 1000;
        DToO = 1000;

        //From oceans to x
        OToM = 1000;
        OToD = 1000;

    }
    else {
        //std::cout<< "You entered an invalid character."<<std::endl;
        //return;//Not sure how to exit here
        die("You entered an invalid character.");
    }
    cout << weights.push_back(MToM) << endl;
    cout << weights.push_back(MToP) << endl;
    cout << weights.push_back(MToF) << endl;
    cout << weights.push_back(MToD) << endl;
    cout << weights.push_back(MToO) << endl;

    cout << weights.push_back(PToM) << endl;
    cout << weights.push_back(PToP) << endl;
    cout << weights.push_back(PToF) << endl;
    cout << weights.push_back(PToD) << endl;
    cout << weights.push_back(PToO) << endl;

    cout << weights.push_back(FToM) << endl;
    cout << weights.push_back(FToP) << endl;
    cout << weights.push_back(FToF) << endl;
    cout << weights.push_back(FToD) << endl;
    cout << weights.push_back(FToO) << endl;

    cout << weights.push_back(DToM) << endl;
    cout << weights.push_back(DToP) << endl;
    cout << weights.push_back(DToF) << endl;
    cout << weights.push_back(DToD) << endl;
    cout << weights.push_back(DToO) << endl;

    cout << weights.push_back(OToM) << endl;
    cout << weights.push_back(OToP) << endl;
    cout << weights.push_back(OToF) << endl;
    cout << weights.push_back(OToD) << endl;
    cout << weights.push_back(OToO) << endl;

    weights.print();
    cout << "after xToY" << endl;
    //TODO make the graph from the map here
    char holdForTranslate;//Current tile

    //To hold the ints from insert so we can connect, -1 will be my "invalid" value
    cout << "before inserts" << endl;
    Matrix<int> holdInserts(m.get_width(), m.get_height(), -1);// 10 by 10 matrix filled with -1 by default. Default size is 100 but we can make it bigger

    for (int i = 0; i < m.get_height(); i++) {//Iterate over the height
        for (int j = 0; j < m.get_width(); j++) {//Iterate over the width
            cout << "i=" << i << ", j=" << j << endl;
            //Get nodes and surroundings
            holdForTranslate = m.get(j, i);
            //Since connect requires us to know the values that we want to connect, we need store ints so lets use a matrix

            if (holdForTranslate != '!') {//If the center is invalid then nothing should connect to it
                holdInserts.set(j, i, g->insert(holdForTranslate));//Do all the inserts before the connects, does not increase big O time complexity because it isn't nested
            }
            //"else" Do nothing, Liam would normally use a else break here since we reached the end of valid
            //Characters for the line but we are NOT allowed to use breaks
        }
    }
    cout << "after inserts" << endl;
    g->print();
    cout << "before connects" << endl;
    //inserts done, now we connect
    int source = -1;
    int destination = -1;
    int leftDistance = 1000;
    int upDistance = 1000;
    int rightDistance = 1000;
    int downDistance = 1000;
    char sourceC='!';//So we don't have to spam "m.get"
    char leftC='!';
    char upC='!';
    char rightC='!';
    char downC='!';
    int holdIndex = 0;//Lets us check if a value is impossible for the character before connecting it
    cout << "Map height:" << m.get_height() << endl;
    cout << "Map width:" << m.get_width() << endl;
    //TO FIND THE EDGE WEIGHT I AM GOING TO MAKE AN ARRAY OF ALL THE "XToY" VALUES AND USE THE "findWeight" FUNCTION TO GET THE RIGHT INDEX
    for (int i = 0; i < m.get_height(); i++) {//Iterate over the height
        for (int j = 0; j < m.get_width(); j++) {//Iterate over the width
            source = holdInserts.get(j, i);
            sourceC = m.get(j, i);
            //Three checks is a little excessive but I'll fix it later
            //Get map chars //TODO Add checks to see if we're at an edge
            cout << "sourceC:" << sourceC << endl;
            if (j > 0) {
                leftC = m.get(j - 1, i);
            }
            cout << "leftC:" << leftC << endl;
            if (i > 0) {
                upC = m.get(j, i - 1);
            }
            cout << "upC:" << upC << endl;
            if (j < m.get_width()-1) {//Or is it m.get_width()-1
                rightC = m.get(j + 1, i);
            }
            cout << "rightC:" << rightC << endl;
            if (i < m.get_height()-1) {//Or is it m.get_height()-1
                downC = m.get(j, i + 1);
            }
            cout << "downC:" << downC << endl;
            //Get all the weights     //TODO Add checks to see if we're at an edge        
            if (j > 0&&leftC!='!') {//* lets you dereference int* that makes up the weights array 
                cout << "leftC findWeight" << endl;
                leftDistance = weights.get(findWeight(sourceC, leftC));//Find weight takes a source and a destination and returns the index of the appropiate weight in the array "weights"
            }
            if (i > 0 && upC != '!') {
                cout << "upC findWeight" << endl;
                upDistance = weights.get(findWeight(sourceC, upC));
            }
            if (j < m.get_width()-1 && rightC != '!') {
                cout << "rightC findWeight" << endl;
                rightDistance = weights.get(findWeight(sourceC, rightC));
            }
            if (i < m.get_height()-1 && downC != '!') {
                cout << "downC findWeight" << endl;
                downDistance = weights.get(findWeight(sourceC, downC));
            }
            //Connect, source, destination, and edge weight     //TODO Add checks to see if we're at an edge
            cout << "connecting..." << endl;
            cout << "i=" << i << ", j=" << j << endl;
            if (j > 0 && leftDistance!= 1000) {
                cout << "connecting...l" << endl;
                g->connect(source, m.get(j - 1, i), leftDistance);
            }
            if (i > 0 && upDistance != 1000) {
                cout << "connecting...u" << endl;
                g->connect(source, m.get(j, i - 1), upDistance);
            }
            if (j < m.get_width()-1 && rightDistance != 1000) {
                cout << "connecting...r" << endl;
                g->connect(source, m.get(j+1, i), rightDistance);
            }
            if (i < m.get_height()-1 && downDistance != 1000) {
                cout << "connecting...d" << endl;
                cout << "downDistance=" << downDistance << ", source=" << source << endl;
                cout <<"m.get(j, i+1) =" << m.get(j, i + 1) << endl;
                g->connect(source, m.get(j, i+1), downDistance);
            }
            cout << "connected!" << endl;
            sourceC = '!';//Reset to "bad" values to ensure we change these each time
            leftC = '!';
            upC = '!';
            rightC = '!';
            downC = '!';
            leftDistance = 1000;
            upDistance = 1000;
            rightDistance = 1000;
            downDistance = 1000;
        }
    }
    cout << "after connects" << endl;
    return;
}

//Use this to find the index for the weight of the edge
inline int findWeight(char source, char destination) {//1000 is an invalid index
    cout << "start weight" << endl;
    int row = 0;
    int col = 0;
    if (source == '^') {//Mountain to x
        row = 0;
    }
    else if (source == '.') {//Desert to x
        row = 1;
    }
    else if (source == '"') {//Forest to x
        row = 2;
    }
    else if (source == '_') {//Plain to x
        row = 3;
    }
    else if (source == '~') {//Ocean to x
        row = 4;
    }
    else {//Invalid char
        std::cout << "Map to char connect section fail" << std::endl;
        row = 1000;//1000 signifies an invalid path
    }
    if (destination == '^') {//Y to Mountain
        col = 0;
    }
    else if (destination == '.') {//Y to Desert
        col = 1;
    }
    else if (destination == '"') {//Y to Forest
        col = 2;
    }
    else if (destination == '_') {//Y to Plain
        col = 3;
    }
    else if (destination == '~') {//Y to Ocean
        col = 4;
    }
    else {//Invalid char, shouldn't happen
        std::cout << "Map to char connect section fail" << std::endl;
        col = 1000;//1000 signifies an invalid path
    }
    cout << "end weight" << endl;
    cout << "Index returned = " << ((row * 5) + col) << endl;
    return((row * 5) + col);
}
