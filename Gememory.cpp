#include "Gememory.h"

int Gememory::read_obj(const std::string& filename)
{
	std::ifstream file(filename);

	if (!file.is_open())
	{
		std::cout << "can't open " << filename << std::endl;
		return -1;
	}

	std::string line;

	while (getline(file, line))
	{
		if (line.empty()) {
			continue;
		}

		if (line[0] == '#' || (line[0] != 'v' && line[0] != 'f'))
		{
			continue;
		}

		if (line[0] == 'v' && line[1] == ' ')
		{
			std::string temp_ver;
			std::istringstream iss(line);
			iss >> temp_ver;
			vector3 ver;
			int i = 0;
			while (iss >> temp_ver)
			{
				if (temp_ver[0] == '#')
				{
					break;
				}
				ver[i] = std::stof(temp_ver);
				i++;
			}
			vertexs.push_back(ver);

		}
		else if (line[0] == 'v' && line[1] == 't')
		{
			std::string temp_ver;
			std::istringstream iss(line);
			iss >> temp_ver;
			vector2 ver;
			int i = 0;
			while (iss >> temp_ver)
			{
				if (temp_ver[0] == '#')
				{
					break;
				}
				ver[i] = std::stof(temp_ver);
				++i;
			}
			texcoords.push_back(ver);
		}
		else if (line[0] == 'v' && line[1] == 'n')
		{
			std::string temp_ver;
			std::istringstream iss(line);
			iss >> temp_ver;
			vector3 ver;
			int i = 0;
			while (iss >> temp_ver)
			{
				if (temp_ver[0] == '#')
				{
					break;
				}
				ver[i] = std::stof(temp_ver);
				i++;
			}

			normals.push_back(ver);
		}
		else if (line[0] == 'f' && line[1] == ' ')
		{
			std::string temp_ver;
			std::istringstream iss(line);
			iss >> temp_ver;
			vector3 positions_temp, normals_temp, texcoords_temp;

			int i = 0;

			//f -1334948/-1334948/-1334948 -1334689/-1334689/-1334689 -1334947/-1334947/-1334947
			//f 4//4

			while (iss >> temp_ver)
			{
				if (temp_ver[0] == '#')
				{
					break;
				}


				auto pos = temp_ver.find('/');
				positions_temp[i] = std::stoi(temp_ver.substr(0, pos));

				if (positions_temp[i] > 0)
				{
					positions_temp[i] -= 1;
				}
				else
				{
					positions_temp[i] += vertexs.size();
				}


				auto new_pos = temp_ver.find('/', pos + 1);

				if (new_pos - pos - 1 > 0)
				{
					texcoords_temp[i] = std::stoi(temp_ver.substr(pos + 1, new_pos - pos - 1));
					if (texcoords_temp[i] > 0)
					{
						texcoords_temp[i] -= 1;
					}
					else
					{
						texcoords_temp[i] += texcoords.size();
					}
				}

				normals_temp[i] = std::stoi(temp_ver.substr(new_pos + 1, temp_ver.size() - new_pos - 1));
				if (normals_temp[i] > 0)
				{
					normals_temp[i] -= 1;
				}
				else
				{
					normals_temp[i] += normals.size();
				}

				++i;
			}

			positionIdxs.push_back(positions_temp);
			texCoordIdxs.push_back(texcoords_temp);
			normalIdxs.push_back(normals_temp);

		}
	}

	file.close();
}