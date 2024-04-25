#include <cmath>
#include <iterator>
#include <iostream>
#include <vector>

#include "cs225/HSLAPixel.h"
#include "cs225/PNG.h"
#include "Point.h"

#include "ImageTraversal.h"

namespace Traversals {
  /**
  * Calculates a metric for the difference between two pixels, used to
  * calculate if a pixel is within a tolerance.
  *
  * @param p1 First pixel
  * @param p2 Second pixel
  * @return the difference between two HSLAPixels
  */
  double calculateDelta(const HSLAPixel & p1, const HSLAPixel & p2) {
    double h = fabs(p1.h - p2.h);
    double s = p1.s - p2.s;
    double l = p1.l - p2.l;

    // Handle the case where we found the bigger angle between two hues:
    if (h > 180) { h = 360 - h; }
    h /= 360;

    return sqrt((h*h) + (s*s) + (l*l));
  }
  
  /**
  * Adds a Point for the bfs traversal to visit at some point in the future.
  * @param work_list the deque storing a list of points to be processed
  * @param point the point to be added
  */
  void bfs_add(std::deque<Point> & work_list, const Point & point) {
    work_list.push_front(point);
  }

  /**
  * Adds a Point for the dfs traversal to visit at some point in the future.
  * @param work_list the deque storing a list of points to be processed
  * @param point the point to be added
  */
  void dfs_add(std::deque<Point> & work_list, const Point & point) {
    work_list.push_front(point);
  }

  /**
  * Removes the current Point in the bfs traversal
  * @param work_list the deque storing a list of points to be processed
  */
  void bfs_pop(std::deque<Point> & work_list) {
    work_list.pop_back();
  }

  /**
  * Removes the current Point in the dfs traversal
  * @param work_list the deque storing a list of points to be processed
  */
  void dfs_pop(std::deque<Point> & work_list) {
    work_list.pop_front();
  }

  /**
   * Returns the current Point in the bfs traversal
   * @param work_list the deque storing a list of points to be processed
   * @return the current Point 
   */
  Point bfs_peek(std::deque<Point> & work_list) {
    return work_list.back();
  }

  /**
   * Returns the current Point in the dfs traversal
   * @param work_list the deque storing a list of points to be processed
   * @return the current Point 
   */
  Point dfs_peek(std::deque<Point> & work_list) {
    return work_list.front();
  }

  /**
  * Initializes a ImageTraversal on a given `png` image,
  * starting at `start`, and with a given `tolerance`.
  * @param png The image this traversal is going to traverse
  * @param start The start point of this traversal
  * @param tolerance If the current point is too different (difference larger than tolerance) with the start point,
  * it will not be included in this traversal
  * @param fns the set of functions describing a traversal's operation
  */
  ImageTraversal::ImageTraversal(const PNG & png, const Point & start, double tolerance, TraversalFunctions fns):
    png_(png),
    start_(start),
    tolerance_(tolerance),
    fns_(fns){
  }

  /**
  * Returns an iterator for the traversal starting at the first point.
  */
  ImageTraversal::Iterator ImageTraversal::begin(){
    return ImageTraversal::Iterator(this);
  }

  /**
  * Returns an iterator for the traversal one past the end of the traversal.
  */
  ImageTraversal::Iterator ImageTraversal::end(){
    return ImageTraversal::Iterator();
  }

  /**
  * Default iterator constructor.
  */
  ImageTraversal::Iterator::Iterator(): 
    traversal_(nullptr),
    work_list_(std::deque<Point>()),
    visited_(std::set<Point,PointCmp>()) {
  }

  ImageTraversal::Iterator::Iterator(const ImageTraversal* traversal): 
    traversal_(traversal),
    work_list_(std::deque<Point>()),
    visited_(std::set<Point,PointCmp>()){
      work_list_.push_front(traversal_->start_);
  }

  /**
  * Iterator increment operator.
  *
  * Advances the traversal of the image.
  */
  ImageTraversal::Iterator & ImageTraversal::Iterator::operator++() {
    if(!empty()){
      Point cur = traversal_->fns_.peek(work_list_);
      traversal_->fns_.pop(work_list_);
      visited_.insert(cur);
      

      std::vector<Point> points{};
      if(cur.x < traversal_->png_.width() - 1){
        points.push_back(Point(cur.x+1,cur.y));
      }
      if(cur.y < traversal_->png_.height() - 1){
        points.push_back(Point(cur.x,cur.y+1));
      }
      if(cur.x > 0){
        points.push_back(Point(cur.x-1,cur.y));
      }
      if(cur.y > 0){
        points.push_back(Point(cur.x,cur.y-1));
      }
      
      for(Point p : points){
        if(visited_.count(p) == 0 &&
           calculateDelta(traversal_->png_.getPixel(traversal_->start_.x,traversal_->start_.y),traversal_->png_.getPixel(p.x,p.y)) < traversal_->tolerance_){
        
          traversal_->fns_.add(work_list_, p);
        }
      }
      
      while(!empty() && visited_.count(traversal_->fns_.peek(work_list_)) != 0){
        traversal_->fns_.pop(work_list_);
      }
    }
    return *this;
  }

  /**
  * Iterator accessor operator.
  *
  * Accesses the current Point in the ImageTraversal.
  */
  Point ImageTraversal::Iterator::operator*() {
    return traversal_->fns_.peek(work_list_);
  }

  /**
  * Iterator inequality operator.
  *
  * Determines if two iterators are not equal.
  */
  bool ImageTraversal::Iterator::operator!=(const ImageTraversal::Iterator &other) {
    return work_list_ != other.work_list_;
  }

  /**
   * Iterator size function.
   *
   * @return size_t the size of the iterator work queue.
   */
  size_t ImageTraversal::Iterator::size() const {
    return work_list_.size();
  }

  /**
   * Iterator empty function.
   *
   * @return bool whether the iterator work queue is empty.
   */
  bool ImageTraversal::Iterator::empty() const {
    return work_list_.empty();
  }

}