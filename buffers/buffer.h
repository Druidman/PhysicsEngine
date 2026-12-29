#pragma once
#include "bufferBase.h"
#include <span>

template <typename T, GLenum target>
class Buffer : public BufferBase {
  public:
    Buffer() : BufferBase(target){};


    void setData(const T data){
      return BufferBase::setData(&data, sizeof(T));
    };

    void updateData(size_t start, const T data){
      return BufferBase::updateData(start, sizeof(T), &data);
    };

    size_t appendData(const T data){
      return BufferBase::appendData(&data, sizeof(T));
    };

    void setData(std::span<const T> data){
      return BufferBase::setData(data.data(), data.size_bytes());
    };
    size_t appendData(std::span<const T> data){
      return BufferBase::appendData(data.data(), data.size_bytes());
    };

    void updateData(size_t start, std::span<const T> data){
      return BufferBase::updateData(start, data.size_bytes(), data.data());
    }
};