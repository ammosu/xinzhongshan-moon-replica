#pragma once
// 場景總表：影片版與走路版共用
#include "ground.hpp"
#ifdef ROUTE
#include <set>
#include "grind.hpp"
#endif
#include "walls.hpp"
#include "kit.hpp"
#ifdef ROUTE
#include "model.hpp"
#endif
#include "exit.hpp"
#include "city.hpp"
#include "plants.hpp"
#include "tower.hpp"
#include "street.hpp"
#include "props.hpp"
#include "south.hpp"
#ifdef ROUTE
#include "route.hpp"
#endif
void scene(){GLASS=newPart();parts[GLASS].glass=true;DECAL=newPart();parts[DECAL].decal=true;buildGroundMap();ground();walls();exitHall();moon();oldHouse();apartment();greenBuilding();brownTower();greyTower();eastSide();farCity();eastStreet();plants();props();if(WALK)south();
#ifdef ROUTE
 route();
#endif
}
