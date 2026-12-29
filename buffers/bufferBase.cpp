#include "bufferBase.h"

#include <iostream>
#include "../vendor/glad/glad.h"



void BufferBase::updateData(size_t start, size_t size, const void* data){
  if (start > buffer_size){
    std::cout << "Buffer update start pos overflow" << std::endl;
    exit(0);
  }
  if (start + size > buffer_size){
    // needs to expand
    this->expandBuffer(start + size - buffer_size);
  }

  bind();
  glBufferSubData(type, start, size, data);

  if (start+size > used_size){
    used_size = start+size;
  }
  
  // done
}
void BufferBase::allocate(size_t size){
  
  if (size == 0){
    std::cout << "cannot allocate 0 bytes for a buffer" << std::endl;
    exit(0);
  }
  
  bind();
  glBufferData(type, size, nullptr, GL_DYNAMIC_DRAW);

  buffer_size = size;
  used_size = 0;
  unbind();
    
}

size_t BufferBase::appendData(const void* data, size_t size) {
  size_t start = used_size;
  updateData(start, size, data);
  return start;
}

void BufferBase::setData(const void* data, size_t size) {
  bind();
  std::cout << "SET DATA: " << sizeof(data) << std::endl;
  glBufferData(type, size, data, GL_DYNAMIC_DRAW);
  buffer_size = size;
  used_size = size;
}

void BufferBase::expandBuffer(size_t by){
  if (by == 0){
    return;
  }

  if (buffer_size == 0 || used_size == 0){
    // no data loss
    this->allocate(by);
  }
  else {
    // save buffer states
    size_t originalUsedSize = used_size;
    size_t originalBufferSize = buffer_size;
    GLuint originalType = type;

    // log
    // std::cout << "need expansion by: " << by << '\n';
    
    // 1. make new buffer
    BufferBase tempBuf(GL_COPY_WRITE_BUFFER);
    tempBuf.allocate(buffer_size);
    
    // 2. copy data to it
    this->changeType(GL_COPY_READ_BUFFER);
    // tempBuf is already a write buffer

    tempBuf.bind();
    this->bind();
    glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER, 0, 0, buffer_size);
    glBindBuffer(GL_COPY_WRITE_BUFFER, 0);
    glBindBuffer(GL_COPY_READ_BUFFER,  0);


    
    // 3. data is saved so expand the old buf
    // std::cout << "Need to allocate: " << buffer_size + by << '\n';
    this->allocate(buffer_size + by);
    // std::cout << "Size after allocation: " << buffer_size << '\n';
    


    // 4. copy data from temp buffer 
    this->changeType(GL_COPY_WRITE_BUFFER);
    tempBuf.changeType(GL_COPY_READ_BUFFER);

    this->bind();
    tempBuf.bind();
    glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER, 0, 0, originalBufferSize);
    glBindBuffer(GL_COPY_WRITE_BUFFER, 0);
    glBindBuffer(GL_COPY_READ_BUFFER,  0);

    // return to original state with changes
    this->changeType(originalType);  
    this->used_size = originalUsedSize; // got reset during new allocation

    // new buffer deletes automatically via destructor
  }
  

}