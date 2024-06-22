#pragma once
#include "SimpleMesh.h"

class Rasterizer {
public:
	Rasterizer(std::string _path) : path(_path) {}

	void rasterize() {
		//load mesh
		if (!mesh.loadMesh(path)) {
			std::cout << "Mesh file wasn't read successfully at location: " << path << std::endl;
			return;
		}
	}

private:
	SimpleMesh mesh;
	const std::string path;
};
