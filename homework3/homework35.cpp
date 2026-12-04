#include <iostream>
#include <stdexcept>
#include <string>

class TempFile {
 public:
  explicit TempFile(const std::string& name)
      : name_(name) {
    std::cout << "acquired " << name_ << '\n';
    ++actcount_;
    acq_ = true;
  }

  ~TempFile() {
    if (acq_) {
      acq_ = false;
      --actcount_;
      std::cout << "released " << name_ << '\n';
    }
  }

  TempFile(const TempFile&) = delete;
  TempFile& operator=(const TempFile&) = delete;

  void use() const {
    if (acq_) {
      std::cout << "using " << name_ << '\n';
    }
  }

  void UseFor(const std::string& purpose) const {
    if (acq_) {
      std::cout << "using " << name_
                << " for " << purpose << '\n';
    }
  }

  static int ActiveCount() {
    return actcount_;
  }

 private:
  std::string name_;
  bool acq_ = false;
  inline static int actcount_ = 0;
};

void PrintState() {
  if (TempFile::ActiveCount() == 0) {
    std::cout << "free\n";
  } else {
    std::cout << "busy:" << TempFile::ActiveCount() << '\n';
  }
}

int main() {
  {
    TempFile printer("lab-printer");
    printer.use();
    printer.UseFor("report");
  }

  PrintState();

  try {
    TempFile printer("lab-printer");
    throw std::runtime_error("simulated failure");
  } catch (const std::exception& error) {
    std::cout << "error: " << error.what() << '\n';
  }

  PrintState();

  return 0;
}
