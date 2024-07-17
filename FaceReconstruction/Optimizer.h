#include "Rasterization.h"
#include "FaceModel.h"
#include "ceres/ceres.h"
//#include <opencv2/opencv.hpp>
#include "FreeImage.h"
#include <math.h>


int flr(const ceres::Jet<double, 498>& jet) {
    return std::floor(jet.a);
}

int flr(const double& val) {
    return std::floor(val);
}

struct SparseLoss{
    SparseLoss(const ParametricModel& model_, Projector& projector_, int& point_, Eigen::Vector2d& target_, const float& w_)
        : model(model_), projector(projector_), point(point_), target(target_), w(w_) {
    
    //Eigen::VectorXi landmarks = Eigen::Map<Eigen::VectorXi>(values.data(), values.size());
    }

    template <typename T>
    bool operator()(const T* const theta, const T* const phi, const T* const psi, const T* const x, const T* const y, const T* const z,  T* residuals) const {

        Eigen::Matrix<double, 199, 1> shape_;
        Eigen::Matrix<double, 100, 1> expression_;
        Eigen::Matrix<double, 199, 1> color_;

        shape_.setConstant(0.0);
        expression_.setConstant(0.0);
        color_.setConstant(0.0);

        Eigen::Matrix<T, Eigen::Dynamic, 1> shape = shape_.template cast<T>();
        Eigen::Matrix<T, Eigen::Dynamic, 1> expression = expression_.template cast<T>();
        Eigen::Matrix<T, Eigen::Dynamic, 1> color = color_.template cast<T>();
        if (int(point) > 47439){
            std::cout << "ERROR: " << point << std::endl;

            std::cout << "ERROR: " << int(point) << std::endl;
        }
        std::pair<Eigen::Matrix<T, Eigen::Dynamic, 1>, Eigen::Matrix<T, Eigen::Dynamic, 1>> face_point = model.get_face_point<T>(shape, expression, color, point);
        //cv::Mat sampled(image.rows, image.cols, float, cv::Scalar(0.0, 0.0, 0.0));

        Eigen::Matrix<T, 2, 1> prj = projector.perspectiveProject<T>(face_point.first, *theta, *phi ,*psi, *x, *y, *z);

        residuals[0] = (prj[0] - target[0])*T(w);
        residuals[1] = (prj[1] - target[1])*T(w);

       return true;
    }
private:
const ParametricModel model;
const Projector projector;
int point;
Eigen::Vector2d target;
const float w;
};

struct PhotometricCostFunction {
    PhotometricCostFunction(const ParametricModel& model_, Projector& projector_, FIBITMAP* image_, const int& point_, const float& w_)
        : model(model_), projector(projector_), image(image_), point(point_), w(w_) {}

    template <typename T>
    bool operator()(const T* const shape_, const T* const expression_, const T* const color_, T* residuals) const {
    
        Eigen::Map<const Eigen::Matrix<T, Eigen::Dynamic, 1>> shape(shape_, 199);
        Eigen::Map<const Eigen::Matrix<T, Eigen::Dynamic, 1>> expression(expression_, 100);
        Eigen::Map<const Eigen::Matrix<T, Eigen::Dynamic, 1>> color(color_, 199);

        std::pair<Eigen::Matrix<T, Eigen::Dynamic, 1>, Eigen::Matrix<T, Eigen::Dynamic, 1>> face_point = model.get_face_point<T>(shape, expression, color, point);
        //cv::Mat sampled(image.rows, image.cols, float, cv::Scalar(0.0, 0.0, 0.0));

          
            Eigen::Matrix<T, 2, 1> prj = projector.perspectiveProject<T>(face_point.first);

            unsigned x_low;
            unsigned y_low;

            x_low = flr(prj[0]);
            y_low = flr(prj[1]);

            T x_w(T(x_low) + T(1) - T(prj[0]));
            T y_w(T(y_low) + T(1) - T(prj[1]));

            RGBQUAD p_11;
            RGBQUAD p_12;
            RGBQUAD p_21;
            RGBQUAD p_22;

            FreeImage_GetPixelColor(image, x_low, y_low, &p_11);
            FreeImage_GetPixelColor(image, x_low+1, y_low, &p_12);
            FreeImage_GetPixelColor(image, x_low, y_low+1, &p_21);
            FreeImage_GetPixelColor(image, x_low+1, y_low+1, &p_22);

            Eigen::Matrix<T, 3, 1> p11((T)p_11.rgbRed, (T)p_11.rgbGreen, (T)p_11.rgbBlue);
            Eigen::Matrix<T, 3, 1> p12((T)p_12.rgbRed, (T)p_12.rgbGreen, (T)p_12.rgbBlue);
            Eigen::Matrix<T, 3, 1> p21((T)p_21.rgbRed, (T)p_21.rgbGreen, (T)p_21.rgbBlue);
            Eigen::Matrix<T, 3, 1> p22((T)p_22.rgbRed, (T)p_22.rgbGreen, (T)p_22.rgbBlue);

            Eigen::Matrix<T, Eigen::Dynamic, 1> x1(x_w * p11 + (T(1)-x_w) * p12);
            Eigen::Matrix<T, Eigen::Dynamic, 1> x2(x_w * p21 + (T(1)-x_w) * p22);
            Eigen::Matrix<T, Eigen::Dynamic, 1> sampled(y_w * x1 + (T(1)-y_w) * x2);

            Eigen::Matrix<T, Eigen::Dynamic, 1> err = sampled - face_point.second;

            residuals[0] = err[0]*T(w);
            residuals[1] = err[1]*T(w);
            residuals[2] = err[2]*T(w);
            auto s_var = (shape.array() / model.shape_var.template cast<T>().array());
            for (int i = 3; i < 202; ++i) {
            residuals[i] = s_var[i-3];
        }
            auto e_var = (expression.array() / model.expression_var.template cast<T>().array());
            for (int i = 202; i < 302; ++i) {
            residuals[i] = e_var[i-202];
        }
            auto c_var = (color.array() / model.color_var.template cast<T>().array());
            for (int i = 302; i < 501; ++i) {
            residuals[i] = c_var[i-302];
        }

       return true;
    }

private:
    const ParametricModel model;
    const Projector projector;
    FIBITMAP* image;
    const int point;
    const float w;
};

/*
struct ColorCostFunction {
    ColorCostFunction(const ParametricModel& model_, const Projector& projector_, FIBITMAP* image_, const double* shape_, const double* expression_, const float& w_)
        : model(model_), projector(projector_), image(image_), w(w_) {}

    template <typename T>
    bool operator()(const T* const color_, T* residuals) const {
    
        Eigen::Map<const Eigen::Matrix<double, 199, 1>> shape(shape_, 199);
        Eigen::Map<const Eigen::Matrix<double, 100, 1>> expression(expression_, 100);
        Eigen::Map<const Eigen::Matrix<T, Eigen::Dynamic, 1>> color(color_, 199);

        std::pair<Eigen::Matrix<T, 3, 1>, Eigen::Matrix<T, 3, 1>> face_point = model.get_face_point<T>(shape, expression, color, point);

            Eigen::Matrix<double, 2, 1> prj = projector.perspectiveProject<double>(face_point.first);

            unsigned x_low;
            unsigned y_low;

            x_low = flr(prj[0]);
            y_low = flr(prj[1]);

            double x_w((x_low) + (1) - prj[0]);
            double y_w((y_low) + (1) - prj[1]);

            RGBQUAD p_11;
            RGBQUAD p_12;
            RGBQUAD p_21;
            RGBQUAD p_22;

            FreeImage_GetPixelColor(image, x_low, y_low, &p_11);
            FreeImage_GetPixelColor(image, x_low+1, y_low, &p_12);
            FreeImage_GetPixelColor(image, x_low, y_low+1, &p_21);
            FreeImage_GetPixelColor(image, x_low+1, y_low+1, &p_22);

            Eigen::Matrix<T, 3, 1> p11((T)p_11.rgbRed, (T)p_11.rgbGreen, (T)p_11.rgbBlue);
            Eigen::Matrix<T, 3, 1> p12((T)p_12.rgbRed, (T)p_12.rgbGreen, (T)p_12.rgbBlue);
            Eigen::Matrix<T, 3, 1> p21((T)p_21.rgbRed, (T)p_21.rgbGreen, (T)p_21.rgbBlue);
            Eigen::Matrix<T, 3, 1> p22((T)p_22.rgbRed, (T)p_22.rgbGreen, (T)p_22.rgbBlue);

            Eigen::Matrix<T, 3, 1> x1(x_w * p11 + (T(1)-x_w) * p12);
            Eigen::Matrix<T, 3, 1> x2(x_w * p21 + (T(1)-x_w) * p22);
            Eigen::Matrix<T, 3, 1> sampled(y_w * x1 + (T(1)-y_w) * x2);

            Eigen::Matrix<T, 3, 1> err = sampled - face_point.second;
            std::cout << "adding residuals" << std::endl;
            residuals[0] = err[0];
            residuals[1] = err[1];
            residuals[2] = err[2];

       return true;
    }

private:
    const ParametricModel model;
    const Projector projector;
    FIBITMAP* image;
    const float w;
};









class Optimizer{
    public:
        Optimizer(Projector _p) : projector(_p){

        }

    private:
        Projector projector;
};
*/