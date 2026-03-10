#include <iostream>
#include <random>
#include <checker.h>

using namespace std;
#include <boost/python.hpp>

#ifdef NDEBUG
 // nondebug
#else
    #define BOOST_DEBUG_PYTHON
#endif

Checker::Checker(){}

Checker::~Checker()
{
    if (_tree != nullptr) {
        delete _tree;
    }
}

int Checker::loadMesh(string filename){

//    _logger = spdlog::get("PyLabeler");

    struct stat buffer;
    if(!stat(filename.c_str(), &buffer) == 0){
//        _logger->error("ERROR: {} does not exist",filename);
        cout << "\nERROR: " << filename << " does not exist\n" << endl;
        return 1;
    }
    CGAL::IO::read_OFF(filename, _gt_mesh);
    if(_gt_mesh.number_of_faces() == 0){
//        _logger->error("ERROR: Mesh has no faces");
        cout << "\nERROR: Mesh has no faces\n" << endl;
        return 1;
    }
//    _logger->debug("Mesh loaded successfully");

    initTree();

    return 0;

}

bpn::ndarray Checker::check(const bpn::ndarray& points){

    auto inside_tester = Point_inside(*_tree);


    bp::list contains;
    bpn::dtype booltype = bpn::dtype::get_builtin<bool>();
    for(int i = 0; i < points.shape(0); i++){
//        cout << "check " << bp::extract<double>(points[i][0]) << " " << bp::extract<double>(points[i][1]) << " " << bp::extract<double>(points[i][2]) << endl;
        contains.append(inside_tester(EPICK::Point_3(bp::extract<double>(points[i][0]),bp::extract<double>(points[i][1]),bp::extract<double>(points[i][2]))) == CGAL::ON_BOUNDED_SIDE);
    }


//    cout << "Labelling successfull" << endl;

    return bpn::array(contains,booltype);
}


void Checker::initTree(){

    _tree = new AABB_Tree(faces(_gt_mesh).first, faces(_gt_mesh).second, _gt_mesh);
    _tree->accelerate_distance_queries();
    // Initialize the point-in-polyhedron tester


}



// good minimal example: https://stackoverflow.com/questions/10701514/how-to-return-numpy-array-from-boostpython
BOOST_PYTHON_MODULE(libMeshContains)
{
    bpn::initialize();
    bp::class_<Checker>("Checker",bp::init<>())
            .def("loadMesh", &Checker::loadMesh)
            .def("check", &Checker::check)
    ;
}
