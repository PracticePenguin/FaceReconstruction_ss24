#pragma once
#include "SimpleMesh.h"

class Projector {
public:
	Projector() = default;

	Projector(double _w, double _h, double _cx, double _cy) : w(_w), h(_h), cx(_cx), cy(_cy), theta(0.0), phi(0.0), psi(0.0), x(0.0), y(-30.0), z(300.0){}

	template <typename T>
	Eigen::Matrix<T, 2, 1> perspectiveProject(Eigen::Matrix<T, 3, 1> point) const {

		Eigen::Matrix<T, 4, 4> em = getExtrinsicsMatrix<T>();
		Eigen::Matrix<T, 4, 1> point_homo(point.x(), point.y(), point.z(), T(1));
		Eigen::Matrix<T, 3, 1> point_trans = (em * point_homo).segment(0,3);
		point_trans[1] = -point_trans[1];
		Eigen::Matrix<T, 3, 3> im = getIntrinsicsMatrix<T>();

		Eigen::Matrix<T, 3, 1> vdot = im * point_trans;

		Eigen::Matrix<T, 2, 1> result;
		result << T(vdot.x()) / T(vdot.z()), T(vdot.y()) / T(vdot.z());
		return result;
	}

		template <typename T>
	Eigen::Matrix<T, 2, 1> perspectiveProject(Eigen::Matrix<T, 3, 1> point, const T theta,const T phi,const T psi,const T x,const T y,const T z) const {

		Eigen::Matrix<T, 4, 4> em = getExtrinsicsMatrix<T>(theta, phi , psi, x, y, z);
		Eigen::Matrix<T, 4, 1> point_homo(point.x(), -point.y(), point.z(), T(1));
		Eigen::Matrix<T, 3, 1> point_trans = (em * point_homo).segment(0,3);
		Eigen::Matrix<T, 3, 3> im = getIntrinsicsMatrix<T>();

		Eigen::Matrix<T, 3, 1> vdot = im * point_trans;

		Eigen::Matrix<T, 2, 1> result;
		result << T(vdot.x()) / T(vdot.z()), T(vdot.y()) / T(vdot.z());
		return result;
	}

	template <typename T>
	Matrix<T, 3, 3> xyz_R(T theta, T phi, T psi) const {
		Eigen::Matrix<T, 3, 3> Rx, Ry, Rz;
        Rx << T(1), T(0), T(0),
            T(0), T(cos(theta)), T(-sin(theta)),
            T(0), T(sin(theta)), T(cos(theta));

        Ry << T(cos(phi)), T(0), T(sin(phi)),
            T(0), T(1), T(0),
            T(-sin(phi)), T(0), T(cos(phi));

        Rz << T(cos(psi)), T(-sin(psi)), T(0),
            T(sin(psi)), T(cos(psi)), T(0),
            T(0), T(0), T(1);

        Eigen::Matrix<T, 3, 3> R = Rz * Ry * Rx;
		return R;
	}

	double*  get_theta(){
		return &theta;
	}

	double*  get_phi(){
		return &phi;
	}
	double*  get_psi(){
		return &psi;
	}
	double*  get_x(){
		return &x;
	}
	double*  get_y(){
		return &y;
	}
	double*  get_z(){
		return &z;
	}

	template<typename T>
	Matrix<T, 4, 4> getExtrinsicsMatrix() const {
		Matrix<T, 4, 4> result;
		result.block(0,0,3,3) = xyz_R<T>(T(theta), T(phi), T(psi));
		result.block(0, 3, 4, 1) = Vector4d(x, y, z, 1).template cast<T>();
		result.block(2,0,1,3) = -result.block(2,0,1,3);
		return result;
	}

private:
	template<typename T>
	Matrix<T, 3, 3> getIntrinsicsMatrix() const {
		Matrix<T, 3, 3> result;
		result << T(f * w) / T(W), T(0), T(cx), T(0), T(f * h) / T(H), T(cy), T(0), T(0), T(1);
		return result;
	}


	template<typename T>
	Matrix<T, 4, 4> getExtrinsicsMatrix(T theta, T phi, T psi, T x, T y, T z) const {
		Matrix<T, 4, 4> result;
		result.block(0,0,3,3) = xyz_R<T>(T(theta), T(phi), T(psi));
		result.block(0, 3, 4, 1) = Matrix<T, 4, 1>(x, y, z, T(1));
		result.block(2,0,1,3) = -result.block(2,0,1,3);

		return result;
	}

	float f = 4.1;
	float W = 4.54;
	float H = 3.42;
	double w, h, cx, cy, theta, phi, psi, x, y, z;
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


*/