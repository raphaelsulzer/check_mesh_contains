#ifndef CHECKER_H
#define CHECKER_H
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION


#include <numpy/ndarrayobject.h>
#include <boost/python.hpp>
#include <boost/python/numpy.hpp>
#include "boost/tuple/tuple.hpp"
#include "boost/python/object.hpp"
#include <boost/tuple/tuple_comparison.hpp>
#include <random>

using namespace std;
namespace bp = boost::python;
namespace bpn = boost::python::numpy;

#include <CGAL/Surface_mesh.h>
#include <CGAL/Exact_predicates_inexact_constructions_kernel.h>

typedef CGAL::Exact_predicates_inexact_constructions_kernel EPICK;
typedef CGAL::Surface_mesh<EPICK::Point_3>   Inexact_Mesh;


#include <CGAL/Side_of_triangle_mesh.h>
#include <CGAL/point_generators_3.h>
#include <CGAL/Random.h>
typedef CGAL::Side_of_triangle_mesh<Inexact_Mesh, EPICK> Point_inside;
typedef CGAL::AABB_face_graph_triangle_primitive<Inexact_Mesh> Primitive;
typedef CGAL::AABB_traits<EPICK, Primitive> AABB_Traits;
typedef CGAL::AABB_tree<AABB_Traits> AABB_Tree;
typedef AABB_Tree::Point_and_primitive_id Point_and_primitive_id;
typedef boost::optional<AABB_Tree::Intersection_and_primitive_id<EPICK::Ray_3>::Type> Ray_intersection;

#include <CGAL/Delaunay_triangulation_3.h>
#include <CGAL/Delaunay_triangulation_cell_base_3.h>
#include <CGAL/Triangulation_vertex_base_3.h>
typedef CGAL::Triangulation_vertex_base_3<EPICK>    VB;
typedef CGAL::Triangulation_cell_base_3<EPICK>        CB;         // cell base

// Delaunay triangulation data structure
typedef CGAL::Triangulation_data_structure_3<VB, CB>                Tds;        // triangulation data structure
typedef CGAL::Delaunay_triangulation_3<EPICK, Tds>                  Delaunay;   // delaunay triangulation based on triangulation data structure



class Checker
{
public:
//    std::shared_ptr<spdlog::logger> _logger;
    Checker();
    ~Checker();
    int loadMesh(string);
    bpn::ndarray check(const bpn::ndarray& points);
private:
    void initTree();
    // init random generator for coloring
    default_random_engine _generator;

    vector<EPICK::Point_3> _all_sampled_points;
    Inexact_Mesh _gt_mesh;
    AABB_Tree* _tree;
};


#endif
