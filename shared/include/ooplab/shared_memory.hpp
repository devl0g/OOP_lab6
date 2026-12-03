#ifndef _LIB_OOPLAB_HEADER_SHARED_MEMORY_HPP_
#define _LIB_OOPLAB_HEADER_SHARED_MEMORY_HPP_

#include <sys/mman.h>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <optional>
#include <fcntl.h>
#include <unistd.h>

namespace ooplab {

  template<typename T>
  class ReadOnlySharedMemory {
  public:
    explicit ReadOnlySharedMemory(const char* file) : file(file) {}
    ~ReadOnlySharedMemory() {
      unload();
    }
    ReadOnlySharedMemory(const ReadOnlySharedMemory& another) = delete;
    ReadOnlySharedMemory& operator=(const ReadOnlySharedMemory& another) = delete;

    bool load() {
      if (shm_fd != -1 || memory_address.has_value()) {
        std::cerr << "Already loaded\n";
        return false;
      }

      auto fd = open(this->file, O_RDONLY);
      if (fd == -1) {
        std::cerr << "Couldn't open a file: " << strerror(errno) << '\n';
        return false;
      }

      const auto addr { static_cast<T*>(mmap(nullptr, sizeof(T), PROT_READ, MAP_SHARED, fd, 0)) };
      if (addr == MAP_FAILED) {
        close(fd);
        std::cerr << "Couldn't map a file: " << strerror(errno) << '\n';
        return false;
      }

      this->shm_fd = fd;
      this->memory_address = addr;
      return true;
    }

    void unload() {
      if (memory_address.has_value()) munmap(*memory_address, sizeof(T));
      if (shm_fd != -1) close(shm_fd);
    }

    std::optional<const T*> get() const {
      return this->memory_address;
    }

  private:
    const char* file { "" };
    int shm_fd { -1 };
    std::optional<const T*> memory_address { std::nullopt };
  };

  template<typename T>
  class WriteSharedMemory {
  public:
    explicit WriteSharedMemory(const char* file) : file(file) {}
    ~WriteSharedMemory() {
      erase();
      unload();
    }
    WriteSharedMemory(const WriteSharedMemory& another) = delete;
    WriteSharedMemory& operator=(const WriteSharedMemory& another) = delete;

    bool load() {
      if (shm_fd != -1 || memory_address.has_value()) {
        std::cerr << "Already loaded\n";
        return false;
      }

      auto fd = open(this->file, O_CREAT|O_RDWR, S_IRWXU);
      if (fd == -1) {
        std::cerr << "Couldn't open a file: " << strerror(errno) << '\n';
        return false;
      }

      if (ftruncate(fd, sizeof(T)) == -1) {
        close(fd);
        std::cerr << "Couldn't truncate a file: " << strerror(errno) << '\n';
        return false;
      }

      auto addr { static_cast<T*>(mmap(nullptr, sizeof(T), PROT_WRITE|PROT_READ, MAP_SHARED, fd, 0)) };
      if (addr == MAP_FAILED) {
        close(fd);
        std::cerr << "Couldn't map a file: " << strerror(errno) << '\n';
        return false;
      }

      this->shm_fd = fd;
      this->memory_address = addr;
      return true;
    }

    void unload() {
      if (memory_address.has_value()) munmap(*memory_address, sizeof(T));
      if (shm_fd != -1) close(shm_fd);
    }

    void erase() {
      if (memory_address.has_value()) {
        memset(*memory_address, 0, sizeof(T));
      }
    }

    std::optional<T*> get() const {
      return this->memory_address;
    }

  private:
    const char* file { "" };
    int shm_fd { -1 };
    std::optional<T*> memory_address { std::nullopt };
  };

}

#endif
