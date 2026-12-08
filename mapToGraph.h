#pragma once
#include"map.h"
#include "graph.h"

#define BADW 0 //Graph only accepts weights 0-99 so we will use 0 to represent a bad path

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

//Basic order of events
//Figure out what all the weights should be based on the character
//Insert all the map tiles to the graph
//connect all the graph nodes with the appropiate weights
 
//Fill in default values and replace later if needed
//From mountains to x
    Array<int> weights;//Size 24, 5 options for the 5 terrains, 0-24 = 25, lets us grab edge weights quickly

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
        //For the cannot parts we set the value to BADW (bad weight) which is just 0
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
    else if (character == 'B') {//The bird that can fly over mountains but that cannot go in the desert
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
        die("You entered an invalid character.");
    }
	//Store all the weights now that the changes are finalized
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

    char holdForTranslate;//Current tile

    //To hold the ints from insert so we can connect

    Matrix<int> holdInserts(m->get_width(), m->get_height(), -1);// 10 by 10 matrix filled with -1 by default. Default size is 100 but we can make it bigger

    for (int i = 0; i < m->get_height(); i++) {//Iterate over the height
        for (int j = 0; j < m->get_width(); j++) {//Iterate over the width
            //Get nodes and surroundings
            holdForTranslate = m->get(j, i);

            if (holdForTranslate != '!') {//If the center is invalid then nothing should connect to it
                holdInserts.set(j, i, g->insert(holdForTranslate));//Do all the inserts before the connects, does not increase big O time complexity because it isn't nested
            }
            //"else" Do nothing, Liam would normally use a else break here since we reached the end of valid
            //Characters for the line but we are NOT allowed to use breaks
        }
    }

    //inserts done, now we connect
    int source = -1;

	//Edge weights
    int leftDistance = 2000;
    int upDistance = 2000;
    int rightDistance = 2000;
    int downDistance = 2000;

	//Map tiles
    char sourceC='!';//So we don't have to spam "m.get"
    char leftC='!';
    char upC='!';
    char rightC='!';
    char downC='!';

    for (int i = 0; i < m->get_height(); i++) {//Iterate over the height
        for (int j = 0; j < m->get_width(); j++) {//Iterate over the width
			//Get insert value to connect and all the terrains to determine edge weights
            source = holdInserts.get(j, i);
            sourceC = m->get(j, i);
            if (j > 0) {//Not at the left edge
                leftC = m->get(j - 1, i);
            }
            if (i > 0) {//Not at the top
                upC = m->get(j, i - 1);
            }
            if (j < m->get_width()-1) {//Not at the right edge
                rightC = m->get(j + 1, i);
            }
            if (i < m->get_height()-1) {//Not at the bottom
                downC = m->get(j, i + 1);
            }
            //Get all the weights  
            if (j > 0&&leftC!='!') { //Not at the left edge+valid edge
                leftDistance = weights.get(findWeight(sourceC, leftC));//Find weight takes a source and a destination and returns the index of the appropiate weight in the array "weights"
            }
            if (i > 0 && upC != '!') {//Not at the top+valid edge
                upDistance = weights.get(findWeight(sourceC, upC));
            }
            if ((j < m->get_width()-1) && rightC != '!') {//Not at the right edge+valid edge
                rightDistance = weights.get(findWeight(sourceC, rightC));
            }
            if ((i < m->get_height()-1) && downC != '!') {//Not at the bottom+valid edge
                downDistance = weights.get(findWeight(sourceC, downC));
            }
            //Connect format is (source, destination, and edge weight)

			//
			bool gbl = 0;//goodboolleft 
			bool gbu = 0;//goodboolup 
			bool gbr = 0;//goodboolright 
			bool gbd = 0;//goodbooldown 
            if (j > 0 && leftDistance!= BADW) {//Not at the left edge+valid edge weight
                gbl = g->connect(source, holdInserts.get(j - 1, i), leftDistance);
            }
            if ((i > 0) && upDistance != BADW) {//Not at the top+valid edge weight
                gbu = g->connect(source, holdInserts.get(j, i - 1), upDistance);
            }
            if ((j < m->get_width()-1) && rightDistance != BADW) {//Not at the right edge+valid edge weight
                gbr = g->connect(source, holdInserts.get(j+1, i), rightDistance);
            }
            if ((i < m->get_height()-1) && downDistance != BADW) {//Not at the bottom+valid edge weight
                gbd = g->connect(source, holdInserts.get(j, i+1), downDistance);
            }
            sourceC = '!';//Reset to "bad" values to ensure we change these each time
            leftC = '!';
            upC = '!';
            rightC = '!';
            downC = '!';
            leftDistance = 0;
            upDistance = 0;
            rightDistance = 0;
            downDistance = 0;
        }
    }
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
        row = 0;//0 signifies an invalid path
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
        col = 0;//0 signifies an invalid path
    }
    return((row * 5) + col);
}
