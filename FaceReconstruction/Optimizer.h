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

struct PhotometricCostFunction {
    PhotometricCostFunction(const ParametricModel& model_, const Projector& projector_, FIBITMAP* image_, const float& w_)
        : model(model_), projector(projector_), image(image_), w(w_) {}

    template <typename T>
    bool operator()(const T* const shape_, const T* const expression_, const T* const color_, T* residuals) const {
    
        Eigen::Map<const Eigen::Matrix<T, Eigen::Dynamic, 1>> shape(shape_, 199);
        Eigen::Map<const Eigen::Matrix<T, Eigen::Dynamic, 1>> expression(expression_, 100);
        Eigen::Map<const Eigen::Matrix<T, Eigen::Dynamic, 1>> color(color_, 199);

        std::cout << "111111111111111111" << std::endl;

        std::pair<Eigen::Matrix<T, Eigen::Dynamic, 1>, Eigen::Matrix<T, Eigen::Dynamic, 1>> face = model.get_face<T>(shape, expression, color);
        std::cout << "222222222222222222" << std::endl;

        Eigen::Matrix<T, Eigen::Dynamic, 2> projected;
        projected.setZero();
        //cv::Mat sampled(image.rows, image.cols, float, cv::Scalar(0.0, 0.0, 0.0));
        residuals[0] = T(0);

        for (int i=0; i < 47439; i++) {            
                    std::cout << "3333333333333333333" << std::endl;

            Eigen::Matrix<T, 2, 1> prj = projector.perspectiveProject<T>(face.first.segment(i, 3));

            projected(i,0) = T(prj[0]);
            projected(i,1) = T(prj[1]);

            unsigned x_low;
            unsigned y_low;

            x_low = flr(prj[0]);
            y_low = flr(prj[1]);

            T x_w(T(x_low) + T(1) - projected(i, 0));
            T y_w(T(y_low) + T(1) - projected(i, 1));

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

            Eigen::Matrix<T, Eigen::Dynamic, 1> err = sampled - face.second.segment(i, 3);
            std::cout << "adding residuals" << std::endl;
            residuals[0] += err[0];
            residuals[0] += err[1];
            residuals[0] += err[2];

        }

       return true;
    }

private:
    const ParametricModel model;
    const Projector projector;
    FIBITMAP* image;
    const float w;
};

struct ColorCostFunction {
    ColorCostFunction(const ParametricModel& model_, const Projector& projector_, FIBITMAP* image_, const double* shape_, const double* expression_, const float& w_)
        : model(model_), projector(projector_), image(image_), w(w_) {}

    template <typename T>
    bool operator()(const T* const color_, T* residuals) const {
    
        Eigen::Map<const Eigen::Matrix<double, 199, 1>> shape(shape_, 199);
        Eigen::Map<const Eigen::Matrix<double, 100, 1>> expression(expression_, 100);
        Eigen::Map<const Eigen::Matrix<T, Eigen::Dynamic, 1>> color(color_, 199);

        std::pair<Eigen::Matrix<double, Eigen::Dynamic, 1>, Eigen::Matrix<T, Eigen::Dynamic, 1>> face = model.get_face<T>(shape, expression, color);

        Eigen::Matrix<double, Eigen::Dynamic, 2> projected;
        projected.setZero();
        //cv::Mat sampled(image.rows, image.cols, float, cv::Scalar(0.0, 0.0, 0.0));
        residuals[0] = T(0);

        for (int i=0; i < 47439; i++) {            
                    std::cout << ".........." << std::endl;

            Eigen::Matrix<double, 2, 1> prj = projector.perspectiveProject<double>(face.first.segment(i, 3));

            projected(i,0) = (prj[0]);
            projected(i,1) = (prj[1]);

            unsigned x_low;
            unsigned y_low;

            x_low = flr(prj[0]);
            y_low = flr(prj[1]);

            double x_w((x_low) + (1) - projected(i, 0));
            double y_w((y_low) + (1) - projected(i, 1));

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

            Eigen::Matrix<T, Eigen::Dynamic, 1> err = sampled - face.second.segment(i, 3);
            std::cout << "adding residuals" << std::endl;
            residuals[0] += err[0];
            residuals[0] += err[1];
            residuals[0] += err[2];

        }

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