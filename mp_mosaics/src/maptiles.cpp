/**
 * @file maptiles.cpp
 * Code for the maptiles function.
 */

#include <iostream>
#include <map>

#include "maptiles.h"

using namespace std;


Point<3> convertToXYZ(LUVAPixel pixel) {
    return Point<3>( pixel.l, pixel.u, pixel.v );
}

MosaicCanvas* mapTiles(SourceImage const& theSource,
                       vector<TileImage>& theTiles)
{
    MosaicCanvas* to_return = new MosaicCanvas(theSource.getRows(),theSource.getColumns());

    vector<Point<3>> averages{};
    map<Point<3>,TileImage*> dict{};

    for(TileImage& i : theTiles){
        Point<3> p(i.getAverageColor().l, i.getAverageColor().u, i.getAverageColor().v);
        
        averages.push_back(p);
        dict.insert(std::pair<Point<3>,TileImage*>(p,&i));
    }

    
    KDTree tree(averages);

    for(int i = 0; i < theSource.getRows(); i++){
        for(int z = 0; z < theSource.getColumns(); z++){
            LUVAPixel c = theSource.getRegionColor(i,z);
            Point<3> q(c.l, c.u, c.v);

            Point<3> closest = tree.findNearestNeighbor(q);

            to_return->setTile(i,z,dict.at(closest));
        }
    }

    return to_return;
}

