#include "H5Cpp.h"
#include "Eigen.h"
#include <iostream>

using namespace H5;

class ParametricModel
{
public:
        Eigen::VectorXd shape_mean;
        Eigen::MatrixXd shape_basis;
        Eigen::VectorXd shape_var;

        Eigen::VectorXd expression_mean;
        Eigen::MatrixXd expression_basis;
        Eigen::VectorXd expression_var;

        Eigen::VectorXd color_mean;
        Eigen::MatrixXd color_basis;
        Eigen::VectorXd color_var;
        

    ParametricModel(const std::string& f) {     // Constructor

      try {

        H5::Exception::dontPrint();
        // Open an existing HDF5 file
        std::cout << "attempting to read h5 file at " << f << std::endl;

        H5::H5File file(f, H5F_ACC_RDONLY);
      
        std::cout << "initializing the model" << std::endl;

        // List the contents of the root group
        Group root_group = file.openGroup("/");

        std::string shape("shape");
        std::string expression("expression");
        std::string color("color");
        
        get_vals(shape_mean, shape_basis, shape_var, root_group, shape);
        get_vals(expression_mean, expression_basis, expression_var, root_group, expression);
        get_vals(color_mean, color_basis, color_var, root_group, color);
        
        std::cout << "model initialized" << std::endl;
        }catch (H5::Exception& error) {
        std::cerr << "HDF5 Error: " << error.getDetailMsg() << std::endl;
        return;
        } catch (std::exception& ex) {
            std::cerr << "Standard exception: " << ex.what() << std::endl;
            return;

        } catch (...) {
            std::cerr << "An unknown error occurred!" << std::endl;
            return;
        }


    }

    template <typename T>
    std::pair<Eigen::Matrix<T, Eigen::Dynamic, 1>, Eigen::Matrix<T, Eigen::Dynamic, 1>> get_face(
        const Eigen::Matrix<T, Eigen::Dynamic, 1>& shape,
        const Eigen::Matrix<T, Eigen::Dynamic, 1>& expression,
        const Eigen::Matrix<T, Eigen::Dynamic, 1>& color) const {
        
        Eigen::Matrix<T, Eigen::Dynamic, 1> shape_mean_ = shape_mean.template cast<T>();
        Eigen::Matrix<T, Eigen::Dynamic, 1> expression_mean_ = expression_mean.template cast<T>();
        Eigen::Matrix<T, Eigen::Dynamic, 1> color_mean_ = color_mean.template cast<T>();
        
        Eigen::Matrix<T, Eigen::Dynamic, 1> structure = shape_mean_ + shape_basis*shape;
        structure += expression_mean_ + expression_basis*expression;
        
        Eigen::Matrix<T, Eigen::Dynamic, 1> texture = color_mean_ + color_basis.template cast<T>()* color;
        
        return std::make_pair(structure,  texture);
    }

    template <typename T>
    std::pair<Eigen::Matrix<T, Eigen::Dynamic, 1>, Eigen::Matrix<T, Eigen::Dynamic, 1>> get_face(
        const Eigen::Matrix<T, 199, 1>& shape,
        const Eigen::Matrix<T, 100, 1>& expression,
        const Eigen::Matrix<T, 199, 1>& color) const {
            
        Eigen::Matrix<T, Eigen::Dynamic, 1> shape_mean_ = shape_mean.template cast<T>();
        Eigen::Matrix<T, Eigen::Dynamic, 1> expression_mean_ = expression_mean.template cast<T>();
        Eigen::Matrix<T, Eigen::Dynamic, 1> color_mean_ = color_mean.template cast<T>();

        Eigen::Matrix<T, Eigen::Dynamic, 1> structure = shape_mean + shape_basis.template cast<T>()*shape;
        structure += expression_mean_ + expression_basis.template cast<T>()*expression;
       
        Eigen::Matrix<T, Eigen::Dynamic, 1> texture = color_mean_ + color_basis.template cast<T>()* color;
        
        return std::make_pair(structure,  texture);
    }

    template <typename T>
    std::pair<Eigen::Matrix<T, Eigen::Dynamic, 1>, Eigen::Matrix<T, Eigen::Dynamic, 1>> get_face_point(
        const Eigen::Matrix<T, Eigen::Dynamic, 1>& shape,
        const Eigen::Matrix<T, Eigen::Dynamic, 1>& expression,
        const Eigen::Matrix<T, Eigen::Dynamic, 1>& color,
        const int& point) const {

        Eigen::Matrix<T, Eigen::Dynamic, 1> shape_mean_ = (shape_mean.segment(point*3, 3)).template cast<T>();
        Eigen::Matrix<T, Eigen::Dynamic, 1> expression_mean_ = expression_mean.segment(point*3, 3).template cast<T>();
        Eigen::Matrix<T, Eigen::Dynamic, 1> color_mean_ = color_mean.segment(point*3, 3).template cast<T>();

        Eigen::Matrix<T, Eigen::Dynamic, 1> loc = shape_mean_ + shape_basis.block(point*3, 0, 3, 199).template cast<T>()*shape;

        loc += expression_mean_ + expression_basis.block(
            point*3, 0, 3, 100).template cast<T>()*expression;
        Eigen::Matrix<T, Eigen::Dynamic, 1> clr = color_mean_ + color_basis.block(point*3, 0, 3, 199).template cast<T>()* color;
        return std::make_pair(loc,  clr);
    }



   
private:

    void get_vals(Eigen::VectorXd& mean, Eigen::MatrixXd& basis, Eigen::VectorXd& variance, Group& root, const std::string& name){
        DataSet mean_dataset = root.openGroup(name).openGroup("model").openDataSet("mean");
        DataSet pcaBasis = root.openGroup(name).openGroup("model").openDataSet("pcaBasis");
        DataSet pcaVariance = root.openGroup(name).openGroup("model").openDataSet("pcaVariance");

        DataType datatype = mean_dataset.getDataType();
        DataSpace dataspace = mean_dataset.getSpace();

        int rank = dataspace.getSimpleExtentNdims();

        std::vector<hsize_t> mean_dims(rank);
        dataspace.getSimpleExtentDims(mean_dims.data());

        std::vector<double> *data_mean = new std::vector<double>(mean_dims[0]);

        mean_dataset.read(data_mean->data(), PredType::NATIVE_DOUBLE, dataspace, dataspace);

        datatype = pcaBasis.getDataType();
        dataspace = pcaBasis.getSpace();

        rank = dataspace.getSimpleExtentNdims();

        std::vector<hsize_t> pcaBasis_dims(rank);
        dataspace.getSimpleExtentDims(pcaBasis_dims.data());

        std::vector<double> *data_pcaBasis = new std::vector<double>(pcaBasis_dims[0]*pcaBasis_dims[1]);

        pcaBasis.read(data_pcaBasis->data(), PredType::NATIVE_DOUBLE, dataspace, dataspace);
        std::cout << " " << data_pcaBasis->size() << std::endl;

        datatype = pcaVariance.getDataType();
        dataspace = pcaVariance.getSpace();

        rank = dataspace.getSimpleExtentNdims();

        std::vector<hsize_t> pcaVariance_dims(rank);

        dataspace.getSimpleExtentDims(pcaVariance_dims.data());

        std::vector<double> *data_pcaVariance = new std::vector<double>(pcaVariance_dims[0]);

        pcaVariance.read((*data_pcaVariance).data(), PredType::NATIVE_DOUBLE, dataspace, dataspace);

        mean = Eigen::Map<const Eigen::Matrix<double, Eigen::Dynamic, 1>>(data_mean->data(), data_mean->size());
        Eigen::MatrixXd basis_ = Eigen::Map<Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>>(data_pcaBasis->data(), pcaBasis_dims[0], pcaBasis_dims[1]);

        basis = basis_;

        variance = Eigen::Map<const Eigen::Matrix<double, Eigen::Dynamic, 1>>(data_pcaVariance->data(), data_pcaVariance->size());

        return;
    }

};
////////