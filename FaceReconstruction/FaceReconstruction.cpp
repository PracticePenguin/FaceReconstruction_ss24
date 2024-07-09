// FaceReconstruction.cpp : Defines the entry point for the application.
//

#include "FaceReconstruction.h"
#include "Optimizer.h"


using namespace std;

int main()
{
	//cv::Mat mat = cv::imread("arda.png", 0);
	FREE_IMAGE_FORMAT format = FreeImage_GetFileType("arda.png");
    FIBITMAP* image = FreeImage_Load(format, "arda.png");
	int width = FreeImage_GetWidth(image);
    int height = FreeImage_GetHeight(image);

	const ParametricModel model("../model2019_bfm.h5");
	const Projector projector((float)width, (float)height, 0.0f,0.0f);
	ceres::Problem problem;
	float weight = 1.0f;
	Eigen::VectorXd shape(199);
	Eigen::VectorXd expression(100);
	Eigen::VectorXd color(199);

	shape.setConstant(0.005);
	expression.setConstant(0.005);
	color.setConstant(0.005);



	//double const* const* parameters = new double const* const[3] {&angle, &tx, &ty};
	// TODO: For each weighted correspondence create one residual block (check gaussian.cpp for reference)
			problem.AddResidualBlock(
			new ceres::AutoDiffCostFunction<ColorCostFunction, 1, 199>(
				new ColorCostFunction(model, projector, image, shape.data(), expression.data(), weight)
			),
			nullptr, color.data()
		);

	ceres::Solver::Options options;
    options.linear_solver_type = ceres::CGNR; // Use a sparse Cholesky factorization

    // Optionally, configure other parameters
    options.minimizer_progress_to_stdout = true;
    options.num_threads = 4;  // Adjust based on your hardware


	options.max_num_iterations = 10;

	ceres::Solver::Summary summary;
	std::cout << "starting to solve" << std::endl;
	ceres::Solve(options, &problem, &summary);

	std::cout << summary.BriefReport() << std::endl;

	// Output the final values of the translation and rotation (in degree)
	std::cout << "Final shape: " << shape << "\texpression: " << expression << "\tcolor: " << color << std::endl;

	/*
	ParametricModel model("model2019_bfm.h5");

	Eigen::VectorXd shape(199);
	Eigen::VectorXd expression(100);
	Eigen::VectorXd color(199);

	shape.setConstant(0.005);
	expression.setConstant(0.005);
	color.setConstant(0.005);

	std::pair<Eigen::VectorXd, Eigen::VectorXd> face = model.get_face(shape, expression, color);
	std::ofstream outfile("test_face.obj");

    // Check if file is open
    if (!outfile.is_open()) {
        std::cerr << "Error opening file: " << "filename" << std::endl;
        return 1;
    }

    // Write vertices
    for (int i=0; i<face.first.size()/3; i++) {
        outfile << "v " << face.first[3*i] << " " << face.first[3*i + 1] << " " << face.first[3*i + 2]  << " " << face.second[3*i] << " " << face.second[3*i + 1] << " " << face.second[3*i + 2] << std::endl;
    }
*/
	return 0;
}

