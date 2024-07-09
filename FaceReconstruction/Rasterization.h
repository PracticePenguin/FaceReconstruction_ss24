#pragma once
#include "SimpleMesh.h"
#include <FreeImage.h>
#include <fstream>

struct SavedVertex {
	unsigned int x;
	unsigned int y;
	Vector4uc color;
};


class Projector {
public:
	Projector(){}

	Projector(float _w, float _h, float _cx, float _cy) : w(_w), h(_h), cx(_cx), cy(_cy) {}

	Vector2f perspectiveProject(Vector3f point) {
		Matrix3f im = getIntrinsicsMatrix();
		Vector3f vdot = im * point;
		Vector2f result;
		result << vdot.x() / vdot.z(), vdot.y() / vdot.z();
		return result;
	}

	unsigned int getWidth() {
		return w;
	}

	unsigned int getHeight() {
		return h;
	}

private:
	Matrix3f getIntrinsicsMatrix() {
		Matrix3f result;
		result << ((f * w) / W, 0, cx, 0, (f * h) / H, cy, 0, 0, 1);
		return result;
	}

	float f = 4.1f;
	float W = 4.54f;
	float H = 3.42f;
	float cx, cy;
	unsigned int w, h;
};

class Rasterizer {
public:
	Rasterizer(std::string _path, float w, float h) : path(_path) {
		projector = Projector(w, h, w / 2, h / 2);
	}

	BYTE* rasterize() {
		//init
		BYTE* raster = new BYTE[projector.getWidth() * projector.getHeight() * 4]{};
		//load mesh
		readMesh();
		std::vector<Vertex>& vertices = mesh.getVertices();
		readLandmarks();
		//for each vertex 
		for (unsigned int lm : landmarks) {
			Vertex v = vertices[lm];
			//projection
			Vector3f pos;
			pos << v.position.x(), v.position.y(), v.position.z();
			Vector2f pt = projector.perspectiveProject(pos);
			//make coordinates unsigned int
			unsigned int x = static_cast<unsigned int>(pt.x());
			unsigned int y = static_cast<unsigned int>(pt.y());
			int idx = y * projector.getWidth() + x;
			//save projected vertex
			projected.push_back({x, y, v.color});
			//insert color
			raster[idx * 4] = v.color[0];
			raster[idx * 4 + 1] = v.color[1];
			raster[idx * 4 + 2] = v.color[2];
			raster[idx * 4 + 3] = v.color[3];
		}

		return raster;
	}

	void readMesh() {
		if (!mesh.loadMesh(path)) {
			std::cout << "Mesh file wasn't read successfully at location: " << path << std::endl;
		}
	}

	void readLandmarks(){
		std::ifstream file("../../Models/Landmarks68_BFM.anl");
		if (file.is_open()) {
			std::string line;
			std::getline(file, line); // skip first line
			while (std::getline(file, line)) {
				landmarks.push_back(std::stoi(line));
			}
			file.close();
		}
	}

private:
	SimpleMesh mesh;
	const std::string path;
	Projector projector;
	std::vector<SavedVertex> projected;
	std::vector<unsigned int> landmarks;
};
