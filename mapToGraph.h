#pragma once
#include"map.h"
#include "graph.h"

#define BADW 0 //formerly 1000, but I'm trying something 

int findWeight(char source, char destination);

inline void mapToGraph(Map* m, char character, Graph<char>* g) {//The map is our blueprint, the character will determine the next function to call for edge weights,
    //and the graph is the final output.
/*
    Monkey: M
    Bird: B
    Fish: F
    Frog: G

    '^' = high mountain
    '_' = plain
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
    //cout << "Print the map real quick" << endl;
    //m->print();
    //cout << endl;
    //cout << "before xToY" << endl;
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
        MToM = BADW;
        MToP = BADW;
        MToF = BADW;
        MToD = BADW;
        MToO = BADW;

        //From plains to x
        PToM = BADW;
        PToO = BADW;

        //From forests to x
        FToM = BADW;
        FToO = BADW;

        //From deserts to x
        DToM = BADW;
        DToO = BADW;

        //From oceans to x
        OToM = BADW;
        OToP = BADW;
        OToF = BADW;
        OToD = BADW;
        OToO = BADW;

    }
    else if (character == 'B') {//The bird that can fly over mountains but that cannot go in the desert (Should we reduce mountain cost?)
        //For the cannot parts we'll just jack up the edge weights to an extreme amount like 1000
 //From mountains to x
        MToD = BADW;

        //From plains to x
        PToD = BADW;

        //From forests to x
        FToD = BADW;

        //From deserts to x
        DToM = BADW;
        DToP = BADW;
        DToF = BADW;
        DToD = BADW;
        DToO = BADW;

        //From oceans to x
        OToD = BADW;

    }
    else if (character == 'F') {//The fish that must stay in the water
        //For the cannot parts we'll just jack up the edge weights to an extreme amount like 1000
//From mountains to x
        MToM = BADW;
        MToP = BADW;
        MToF = BADW;
        MToD = BADW;
        MToO = BADW;

        //From plains to x
        PToM = BADW;
        PToP = BADW;
        PToF = BADW;
        PToD = BADW;
        PToO = BADW;

        //From forests to x
        FToM = BADW;
        FToP = BADW;
        FToF = BADW;
        FToD = BADW;
        FToO = BADW;

        //From deserts to x
        DToM = BADW;
        DToP = BADW;
        DToF = BADW;
        DToD = BADW;
        DToO = BADW;

        //From oceans to x
        OToM = BADW;
        OToP = BADW;
        OToF = BADW;
        OToD = BADW;
        //Ocean to ocean is the only thing you shouldn't change

    }
    else if (character == 'G') {//The frog that can go everywhere except in the mountains and the desert.
        //For the cannot parts we'll just jack up the edge weights to an extreme amount like 1000
//From mountains to x
        MToM = BADW;
        MToP = BADW;
        MToF = BADW;
        MToD = BADW;
        MToO = BADW;

        //From plains to x
        PToM = BADW;
        PToD = BADW;

        //From forests to x
        FToM = BADW;
        FToD = BADW;

        //From deserts to x
        DToM = BADW;
        DToP = BADW;
        DToF = BADW;
        DToD = BADW;
        DToO = BADW;

        //From oceans to x
        OToM = BADW;
        OToD = BADW;

    }
    else {
        //std::cout<< "You entered an invalid character."<<std::endl;
        //return;//Not sure how to exit here
        die("You entered an invalid character.");
    }
    weights.push_back(MToM);
    weights.push_back(MToP);
    weights.push_back(MToF);
    weights.push_back(MToD);
    weights.push_back(MToO);

    weights.push_back(PToM);
    weights.push_back(PToP);
    weights.push_back(PToF);
    weights.push_back(PToD);
    weights.push_back(PToO);

    weights.push_back(FToM);
    weights.push_back(FToP);
    weights.push_back(FToF);
    weights.push_back(FToD);
    weights.push_back(FToO);

    weights.push_back(DToM);
    weights.push_back(DToP);
    weights.push_back(DToF);
    weights.push_back(DToD);
    weights.push_back(DToO);

    weights.push_back(OToM);
    weights.push_back(OToP);
    weights.push_back(OToF);
    weights.push_back(OToD);
    weights.push_back(OToO);

   // weights.print();
    //cout << "after xToY" << endl;
    //TODO make the graph from the map here
    char holdForTranslate;//Current tile

    //To hold the ints from insert so we can connect, -1 will be my "invalid" value
    //cout << "before inserts" << endl;
    Matrix<int> holdInserts(m->get_width(), m->get_height(), -1);// 10 by 10 matrix filled with -1 by default. Default size is 100 but we can make it bigger

    for (int i = 0; i < m->get_height(); i++) {//Iterate over the height
        for (int j = 0; j < m->get_width(); j++) {//Iterate over the width
            //cout << "i=" << i << ", j=" << j << endl;
            //Get nodes and surroundings
            holdForTranslate = m->get(j, i);
            //cout << "holdForTranslate:" << holdForTranslate << endl;
            //Since connect requires us to know the values that we want to connect, we need store ints so lets use a matrix

            if (holdForTranslate != '!') {//If the center is invalid then nothing should connect to it
                holdInserts.set(j, i, g->insert(holdForTranslate));//Do all the inserts before the connects, does not increase big O time complexity because it isn't nested
            }
            //"else" Do nothing, Liam would normally use a else break here since we reached the end of valid
            //Characters for the line but we are NOT allowed to use breaks
        }
    }

	holdInserts.print();

    //cout << "after inserts" << endl;
    //g->print();
    //cout << "before connects" << endl;
    //inserts done, now we connect
    int source = -1;
    //int destination = -1;
    int leftDistance = 2000;
    int upDistance = 2000;
    int rightDistance = 2000;
    int downDistance = 2000;
    char sourceC='!';//So we don't have to spam "m.get"
    char leftC='!';
    char upC='!';
    char rightC='!';
    char downC='!';
    //int holdIndex = 0;//Lets us check if a value is impossible for the character before connecting it
    //cout << "Map height:" << m.get_height() << endl;
    //cout << "Map width:" << m.get_width() << endl;
    //TO FIND THE EDGE WEIGHT I AM GOING TO MAKE AN ARRAY OF ALL THE "XToY" VALUES AND USE THE "findWeight" FUNCTION TO GET THE RIGHT INDEX
    //TODO USE THE POSITIONS OF THE CHARACTERS FROM THE MAP TO PREVENT THE CHARACTERS FROM SHARING THE SAME SPACES
    for (int i = 0; i < m->get_height(); i++) {//Iterate over the height
        for (int j = 0; j < m->get_width(); j++) {//Iterate over the width
            source = holdInserts.get(j, i);
            sourceC = m->get(j, i);
            //Three checks is a little excessive but I'll fix it later
            //Get map chars //TODO Add checks to see if we're at an edge
            //cout << "sourceC:" << sourceC << endl;
            if (j > 0) {
                leftC = m->get(j - 1, i);
            }
            //cout << "leftC:" << leftC << endl;
            if (i > 0) {
                upC = m->get(j, i - 1);
            }
            //cout << "upC:" << upC << endl;
            if (j < m->get_width()-1) {
                rightC = m->get(j + 1, i);
            }
            //cout << "rightC:" << rightC << endl;
            if (i < m->get_height()-1) {
                downC = m->get(j, i + 1);
            }
            //cout << "downC:" << downC << endl;
            //Get all the weights     //TODO Add checks to see if we're at an edge        
            if (j > 0&&leftC!='!') { 
                //cout << "leftC findWeight" << endl;
                leftDistance = weights.get(findWeight(sourceC, leftC));//Find weight takes a source and a destination and returns the index of the appropiate weight in the array "weights"
            }
            if (i > 0 && upC != '!') {
                //cout << "upC findWeight" << endl;
                upDistance = weights.get(findWeight(sourceC, upC));
            }
            if ((j < m->get_width()-1) && rightC != '!') {
                //cout << "rightC findWeight" << endl;
                rightDistance = weights.get(findWeight(sourceC, rightC));
            }
            if ((i < m->get_height()-1) && downC != '!') {
                //cout << "downC findWeight" << endl;
                downDistance = weights.get(findWeight(sourceC, downC));
            }
            //Connect(source, destination, and edge weight)     //TODO Add checks to see if we're at an edge
            //cout << "connecting..." << endl;
            //cout << "i=" << i << ", j=" << j << endl;
			bool gbl = 0;//goodboolleft 
			bool gbu = 0;//goodboolup 
			bool gbr = 0;//goodboolright 
			bool gbd = 0;//goodbooldown 
            if (j > 0 && leftDistance!= BADW) {
                //cout << "connecting...l" << endl;
                gbl = g->connect(source, holdInserts.get(j - 1, i), leftDistance);
            }
            if ((i > 0) && upDistance != BADW) {
                //cout << "connecting...u" << endl;
                gbu = g->connect(source, holdInserts.get(j, i - 1), upDistance);
            }
            if ((j < m->get_width()-1) && rightDistance != BADW) {
                //cout << "connecting...r" << endl;
                gbr = g->connect(source, holdInserts.get(j+1, i), rightDistance);
            }
            if ((i < m->get_height()-1) && downDistance != BADW) {
                //cout << "connecting...d" << endl;
                //cout << "downDistance=" << downDistance << ", source=" << source << endl;
                //cout <<"m.get(j, i+1) =" << m.get(j, i + 1) << endl;
                gbd = g->connect(source, holdInserts.get(j, i+1), downDistance);
            }
			//if (gb) cout << "GOOD CONNECT (" << i * m->get_width() + j << ")" << endl;
			//if (!gb) cout << "NO GOOD CONNECTS (" << i * m->get_width() + j << ")" << endl;
			cout << "CONNECTING: " << i * m->get_width() + j << endl;
			cout << "\tName: " << character << endl;
			cout << "\tTile: " << sourceC << endl;
			cout << "\tLeft: " << leftC << " " << leftDistance << " " << gbl << endl;
			cout << "\tRight: " << rightC << " " << rightDistance << " " << gbr << endl;
			cout << "\tUp: " << upC << " " << upDistance << " " << gbu << endl;
			cout << "\tDown: " << downC << " " << downDistance << " " << gbd << endl;
            //cout << "connected!" << endl;
            sourceC = '!';//Reset to "bad" values to ensure we change these each time
            leftC = '!';
            upC = '!';
            rightC = '!';
            downC = '!';
            leftDistance = 2000;
            upDistance = 2000;
            rightDistance = 2000;
            downDistance = 2000;
        }
    }
    //cout << "after connects" << endl;
    //g->print();
    //cout << "Bottom of mapToGraph" << endl;
    //m->print();
    return;
}

//Use this to find the index for the weight of the edge
inline int findWeight(char source, char destination) {//1000 is an invalid index
    //cout << "start weight" << endl;
    int row = 0;
    int col = 0;
    if (source == '^') {//Mountain to x
        row = 0;
    }
    else if (source == '.') {//Desert to x
        row = 3;
    }
    else if (source == '"') {//Forest to x
        row = 2;
    }
    else if (source == '_') {//Plain to x
        row = 1;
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
        col = 3;
    }
    else if (destination == '"') {//Y to Forest
        col = 2;
    }
    else if (destination == '_') {//Y to Plain
        col = 1;
    }
    else if (destination == '~') {//Y to Ocean
        col = 4;
    }
    else {//Invalid char, shouldn't happen
        std::cout << "Map to char connect section fail" << std::endl;
        col = 1000;//1000 signifies an invalid path
    }
    //cout << "end weight" << endl;
    //cout << "Index returned = " << ((row * 5) + col) << endl;
    return((row * 5) + col);
}
