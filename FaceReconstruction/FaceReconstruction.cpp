// FaceReconstruction.cpp : Defines the entry point for the application.
//

#include "FaceReconstruction.h"
#include "Optimizer.h"
#include <cstdlib>



using namespace std;

int main()
{
	//cv::Mat mat = cv::imread("arda.png", 0);
	FREE_IMAGE_FORMAT format = FreeImage_GetFileType("arda.png");
    FIBITMAP* image = FreeImage_Load(format, "arda.png");
	int width = FreeImage_GetWidth(image);
    int height = FreeImage_GetHeight(image);

	const char* detect = "source /opt/anaconda3/bin/activate && conda activate 3drecons && python landmark.py -i arda.png -p true";

    // Execute the command
    int result = system(detect);

    if (result != 0) {
        std::cerr << "could not detect 2d landmarks" << std::endl;
    } else {
        std::cerr << "detected landmarks successfully" << std::endl;
    }

	const ParametricModel model("model2019_bfm.h5");
	Projector projector((float)width, (float)height, (float)width/2,(float)height/2);
	ceres::Problem sparse_problem;
	ceres::Problem problem;

	float weight = 0.001f;
	Eigen::VectorXd shape(199);
	Eigen::VectorXd expression(100);
	Eigen::VectorXd color(199);

	shape.setConstant(0.005);
	expression.setConstant(0.005);
	color.setConstant(0.005);

	

	std::vector<int> landmarks_3d ={
	43580,//head left
	30886, //chin
	19697, // head right
	37318,//nose left
	22420, //nose tip
	17220,//nose right
	42292,
	35917,
	18103,
	6841,
	29154, //mouth left
	15888 //mouth right
	};
	
	
			Eigen::Matrix<double, 199, 1> shape_;
        Eigen::Matrix<double, 100, 1> expression_;
        Eigen::Matrix<double, 199, 1> color_;

        shape_.setConstant(0.0);
        expression_.setConstant(0.0);
        color_.setConstant(0.0);
		std::cout << "-------------------" << std::endl;
	for (int i=0; i < 12; i++){
	
			std::cout << projector.perspectiveProject<double>(model.get_face_point<double>(shape_, expression_, color_, landmarks_3d[i]).first) << std::endl;
	}
		std::cout << "+++++++++++++++++++" << std::endl;
	
	
	
	std::string landmark_file_name = "landmarks.log"; // Path to your text file
    std::ifstream landmark_file(landmark_file_name);

    if (!landmark_file.is_open()) {
        std::cerr << "Could not open file " << landmark_file_name << std::endl;
        return EXIT_FAILURE;
    }

    std::string point;
	int cnt = 0;
    while (std::getline(landmark_file, point)) {
        std::istringstream iss(point);
        int x_p, y_p;
        if (!(iss >> x_p >> y_p)) {
            std::cerr << "Error parsing line " << cnt << ": " << point << std::endl;
            continue; // Skip lines that do not contain exactly two integers
        }
		if (int(landmarks_3d[cnt]) > 47439){
            std::cout << "ERROR: " << landmarks_3d[cnt] << std::endl;

            std::cout << "cnt: " << cnt << std::endl;
        }
		Eigen::Vector2d p(x_p, y_p);
		sparse_problem.AddResidualBlock(
			new ceres::AutoDiffCostFunction<SparseLoss, 2, 1, 1, 1, 1, 1, 1>(
				new SparseLoss(model, projector, landmarks_3d[cnt], p, 0.1)
			),
			nullptr, projector.get_theta(), projector.get_phi(), projector.get_psi(), projector.get_x(), projector.get_y(), projector.get_z()
		);
		cnt++;
    }

    landmark_file.close(); // Close the file

	ceres::Solver::Options options_sparse;
    options_sparse.linear_solver_type = ceres::CGNR; // Use a sparse Cholesky factorization

    options_sparse.minimizer_progress_to_stdout = true;
    options_sparse.num_threads = 1;


	options_sparse.max_num_iterations = 100;

	ceres::Solver::Summary summary_sparse;
	std::cout << "starting to solve" << std::endl;
	ceres::Solve(options_sparse, &sparse_problem, &summary_sparse);
	std::cout << "finished solving" << std::endl;

	std::cout << summary_sparse.BriefReport() << std::endl;

	// Output the final values of the translation and rotation (in degree)
	std::cout << "Final extrinsics: " << *projector.get_theta() <<  " " << *projector.get_phi() << " " << *projector.get_psi() << " " << *projector.get_x() << " " << *projector.get_y() << " " << *projector.get_z() << std::endl;


	
		std::cout << "-------------------" << std::endl;
	for (int i=0; i < 12; i++){
	
			std::cout << projector.perspectiveProject<double>(model.get_face_point<double>(shape_, expression_, color_, landmarks_3d[i]).first) << std::endl;
	}
		std::cout << "+++++++++++++++++++" << std::endl;


std::ofstream out_ourient("arda_orientation.obj");

    // Check if file is open
    if (!out_ourient.is_open()) {
        std::cerr << "Error opening file: " << "filename" << std::endl;
        return 1;
    }
	auto face_orient = model.get_face<double>(shape_, expression_, color_);
	auto ext = projector.getExtrinsicsMatrix<double>();

	 for (int i=0; i < 12; i++){
		Eigen::Vector4d p;
		p.segment(0,3) = face_orient.first.segment(3*landmarks_3d[i], 3);
		p[3] = 1.0;
		p = ext * p;
        out_ourient << "v " << p[0] << " " << p[1] << " " << p[2]  << " " << face_orient.second[3*landmarks_3d[i]] << " " << face_orient.second[3*landmarks_3d[i] + 1] << " " << face_orient.second[3*landmarks_3d[i] + 2] << std::endl;
    }
	return 0;

	//double const* const* parameters = new double const* const[3] {&angle, &tx, &ty};
	// TODO: For each weighted correspondence create one residual block (check gaussian.cpp for reference)
		for (int i=0; i<50; i++)
		{
			problem.AddResidualBlock(
			new ceres::AutoDiffCostFunction<PhotometricCostFunction, 501, 199,100,199>(
				new PhotometricCostFunction(model, projector, image, i, weight)
			),
			nullptr, shape.data(), expression.data(), color.data()
		);
		}

	ceres::Solver::Options options;
    options.linear_solver_type = ceres::CGNR; // Use a sparse Cholesky factorization

    // Optionally, configure other parameters
    options.minimizer_progress_to_stdout = true;
    options.num_threads = 1;  // Adjust based on your hardware
	//options.logging_type = ceres::PER_MINIMIZER_ITERATION;


	options.max_num_iterations = 100;

	ceres::Solver::Summary summary;
	std::cout << "starting to solve" << std::endl;
	ceres::Solve(options, &problem, &summary);

	std::cout << summary.BriefReport() << std::endl;

	// Output the final values of the translation and rotation (in degree)
	std::cout << "Final shape: " << shape << "\texpression: " << expression << "\tcolor: " << color << std::endl;


	std::ofstream outfile("arda.obj");

    // Check if file is open
    if (!outfile.is_open()) {
        std::cerr << "Error opening file: " << "filename" << std::endl;
        return 1;
    }
	auto face = model.get_face<double>(shape, expression, color);

	 for (int i=0; i<face.first.size()/3; i++) {
		Eigen::Vector4d p;
		p.segment(0,3) = face.first.segment(3*i, 3);
		p[3] = 1.0;
		p = ext * p;
        outfile << "v " << p[0] << " " << p[1] << " " << p[2]  << " " << face.second[3*i] << " " << face.second[3*i + 1] << " " << face.second[3*i + 2] << std::endl;
    }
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
