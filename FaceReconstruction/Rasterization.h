#pragma once
#include "SimpleMesh.h"
#include <FreeImage.h>
#include <fstream>

class Projector {
public:
	Projector() = default;

	Projector(float _w, float _h, float _cx, float _cy) : w(_w), h(_h), cx(_cx), cy(_cy){}

	template <typename T>
	Eigen::Matrix<T, 2, 1> perspectiveProject(Eigen::Matrix<T, 3, 1> point) const {
		Eigen::Matrix<T, 3, 3> im = getIntrinsicsMatrix().cast<T>();
		Eigen::Matrix<T, 3, 1> vdot = im * point;
		Eigen::Matrix<T, 2, 1> result;
		result << T(vdot.x()) / T(vdot.z()), T(vdot.y()) / T(vdot.z());
		return result;
	}

private:
	Matrix3d getIntrinsicsMatrix() const {
		Matrix3d result;
		result << (f * w) / W, 0, cx, 0, (f * h) / H, cy, 0, 0, 1;
		return result;
	}

	float f = 4.1;
	float W = 4.54;
	float H = 3.42;
	float w, h, cx, cy;
};

/*
class Rasterizer {
public:
	Rasterizer(std::string _path) : path(_path) {

	}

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
	Projector projector;
};


class Projector {
public:
	Projector(float _w, float _h, float _cx, float _cy) : w(_w), h(_h), cx(_cx), cy(_cy){}

	Vector2f perspectiveProject(Vector3f point) {
		Matrix3f im = getIntrinsicsMatrix();
		Vector3f vdot = im * point;
		Vector2f result;
		result << vdot.x() / vdot.z(), vdot.y() / vdot.z();
		return result;
	}

private:
	Matrix3f getIntrinsicsMatrix() {
		Matrix3f result;
		result << (f * w) / W, 0, cx, 0, (f * h) / H, cy, 0, 0, 1;
		return result;
	}

	float f = 4.1;
	float W = 4.54;
	float H = 3.42;
	float w, h, cx, cy;
};
