
#include <bits/stdc++.h>
using namespace std;

class File {
private:
    string name;
    string content;

public:
    File(string n, string c = "") : name(n), content(c) {}

    string getName() const {
        return name;
    }

    void write(string data) {
        content = data;
    }

    void read() const {
        cout << content << endl;
    }

    unique_ptr<File> clone() const {
        return make_unique<File>(*this);
    }
};

class Directory {
private:
    string name;

    Directory* parent = nullptr;  // Non-owning pointer

    vector<unique_ptr<Directory>> directories;
    vector<unique_ptr<File>> files;

public:
    Directory(string n, Directory* p = nullptr)
        : name(n), parent(p) {}

    string getName() const {
        return name;
    }

    Directory* getParent() const {
        return parent;
    }

    Directory* findDirectory(string dirName) {
        for (auto& dir : directories) {
            if (dir->name == dirName)
                return dir.get();
        }
        return nullptr;
    }

    void createDirectory(string dirName) {
        if (findDirectory(dirName)) {
            cout << "Directory already exists\n";
            return;
        }

        directories.push_back(
            make_unique<Directory>(dirName, this)
        );
    }

    void createFile(string fileName) {
        for (auto& file : files) {
            if (file->getName() == fileName) {
                cout << "File already exists\n";
                return;
            }
        }

        files.push_back(make_unique<File>(fileName));
    }

    void list() const {
        cout << "Directory: " << name << "\n";

        for (auto& dir : directories)
            cout << "[DIR]  " << dir->name << "\n";

        for (auto& file : files)
            cout << "[FILE] " << file->getName() << "\n";
    }

    // Prototype Pattern: Deep copy
    unique_ptr<Directory> clone() const {
        auto copy = make_unique<Directory>(name);

        for (auto& file : files)
            copy->files.push_back(file->clone());

        for (auto& dir : directories) {
            auto childCopy = dir->clone();
            childCopy->parent = copy.get();

            copy->directories.push_back(
                move(childCopy)
            );
        }

        return copy;
    }

    friend class FileSystem;
};

class FileSystem {
private:
    unique_ptr<Directory> rootDirectory;
    Directory* currentDirectory;

public:
    FileSystem() {
        rootDirectory = make_unique<Directory>("root");
        currentDirectory = rootDirectory.get();
    }

    bool changeDirectory(string path) {
        Directory* target;

        // Absolute path starts from root.
        if (!path.empty() && path[0] == '/')
            target = rootDirectory.get();
        else
            target = currentDirectory;

        stringstream ss(path);
        string component;

        while (getline(ss, component, '/')) {

            if (component.empty() || component == ".")
                continue;

            if (component == "..") {
                if (target->parent != nullptr)
                    target = target->parent;

                continue;
            }

            Directory* next =
                target->findDirectory(component);

            if (next == nullptr) {
                cout << "Directory not found: "
                     << component << "\n";
                return false;
            }

            target = next;
        }

        currentDirectory = target;
        return true;
    }

    void createDirectory(string name) {
        currentDirectory->createDirectory(name);
    }

    void createFile(string name) {
        currentDirectory->createFile(name);
    }

    void list() {
        currentDirectory->list();
    }

    void goToRoot() {
        currentDirectory = rootDirectory.get();
    }
};

int main() {
    FileSystem fs;

    fs.createDirectory("documents");
    fs.createDirectory("images");

    fs.changeDirectory("/documents");

    fs.createDirectory("projects");
    fs.createFile("resume.pdf");

    fs.changeDirectory("projects");
    fs.createFile("code.cpp");

    fs.list();

    fs.changeDirectory("..");
    fs.list();

    fs.changeDirectory("/images");
    fs.list();

    fs.changeDirectory("/");
    fs.list();

    return 0;
}
