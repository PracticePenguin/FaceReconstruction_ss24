// FaceReconstruction.cpp : Defines the entry point for the application.
//

#include "FaceReconstruction.h"
#include "FaceModel.h"
#include <vector>

int main(int argc, char** argv) {
const std::string FILE_NAME("model2019_bfm.h5");

ParametricModel model(FILE_NAME);
std::cout << model.shape_mean.size() << std::endl;
//std::cout << model.shape_mean << std::endl;
    
    // Check command line arguments
    if (argc != 3) {
        std::cout << "Usage: " << argv[0] << " <image_file> <shape_predictor_68_face_landmarks.dat>" << std::endl;
        return 1;
    }
    
    return 0;
}

