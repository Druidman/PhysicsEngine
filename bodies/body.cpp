#include "body.h"

#include "./bodiesRenderer.h"

void Body::updateRendererTransformState(){
  // update only if renderer is assigned
  if (this->renderer == nullptr){
    return;
  };

  this->renderer->updateBodyTransform(this);

}