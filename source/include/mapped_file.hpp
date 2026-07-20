// [[Claude Generated]] wrapper over mmap

#ifndef OGRE_MAPPED_FILE
#define OGRE_MAPPED_FILE

#include <string>
#include <stdexcept>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

class MappedFile {
public:
    explicit MappedFile(const std::string& filename) {
        fd_ = open(filename.c_str(), O_RDONLY);
        if (fd_ == -1) {
            throw std::runtime_error("ogre: '" + filename + "' no such file or directory");
        }

        struct stat sb;
        if (fstat(fd_, &sb) == -1) {
            close(fd_);
            throw std::runtime_error("ogre: failed to get file stats for " + filename);
        }
        size_ = static_cast<size_t>(sb.st_size);

        // Handle empty files
        if (size_ == 0) {
            data_ = nullptr;
            return;
        }

        data_ = mmap(nullptr, size_, PROT_READ, MAP_PRIVATE, fd_, 0);
        if (data_ == MAP_FAILED) {
            close(fd_);
            throw std::runtime_error("ogre: failed to memory-map " + filename);
        }
    }

    
    ~MappedFile() {
        if (data_ && data_ != MAP_FAILED) {
            munmap(data_, size_);
        }
        if (fd_ != -1) {
            close(fd_);
        }
    }

    
    MappedFile(const MappedFile&) = delete;
    MappedFile& operator=(const MappedFile&) = delete;

    
    MappedFile(MappedFile&& other) noexcept 
        : fd_(other.fd_), data_(other.data_), size_(other.size_) {
        other.fd_ = -1;
        other.data_ = nullptr;
        other.size_ = 0;
    }

    [[nodiscard]] const char* data() const noexcept { return static_cast<const char*>(data_); }
    [[nodiscard]] size_t size() const noexcept { return size_; }

private:
    int fd_ = -1;
    void* data_ = nullptr;
    size_t size_ = 0;
};

#endif
