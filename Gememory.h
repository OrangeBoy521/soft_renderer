#pragma once
#ifndef GEMEMORY_H
#define GEMEMORY_H

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "vector.h"


class Gememory
{
public:
	Gememory() = default;

	int read_obj(const std::string&);
public:
	std::vector<vector3> vertexs;
	std::vector<vector3> normals;
	std::vector<vector2> texcoords;

	std::vector<vector3> positionIdxs;
	std::vector<vector3> texCoordIdxs;
	std::vector<vector3> normalIdxs;
};
#endif // !
