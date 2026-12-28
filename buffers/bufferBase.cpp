#include "bufferBase.h"
#include <iostream>
#include "../vendor/glad/glad.h"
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

void BufferBase::appendData(const void* data, size_t size) {
  // checks
  if (size + used_size > buffer_size){
    // need to grow
    this->expandBuffer(size + used_size - buffer_size);
  };
  bind();
  glBufferSubData(type, used_size, size, data);

  used_size += size;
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
    // 1. make new buffer
    BufferBase newBuf(GL_COPY_WRITE_BUFFER);
    newBuf.allocate(buffer_size);

    // 2. copy data to it

    GLuint originalType = type;
    
    this->changeType(GL_COPY_READ_BUFFER);

    newBuf.bind();
    this->bind();

    glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER, 0, 0, buffer_size);

    glBindBuffer(GL_COPY_WRITE_BUFFER, 0);
    glBindBuffer(GL_COPY_READ_BUFFER,  0);

    // 3. data is saved so expand the old buf
    this->allocate(buffer_size + by);

    // 4. copy newBuf data to old one
    this->changeType(GL_COPY_WRITE_BUFFER);
    newBuf.changeType(GL_COPY_READ_BUFFER);

    glCopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER, 0, 0, buffer_size);

    glBindBuffer(GL_COPY_WRITE_BUFFER, 0);
    glBindBuffer(GL_COPY_READ_BUFFER,  0);

    // return to normal type
    this->changeType(originalType);  

    // new buffer deletes automatically via destructor
  }
  

}