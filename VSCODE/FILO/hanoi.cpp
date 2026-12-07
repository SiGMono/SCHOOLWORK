#include <iostream>
#include <stack>
#include <string>
#include <utility>

class Tower {
public:
    explicit Tower(std::string name) : name_(std::move(name)) {}

    void addDisk(int disk) {
        disks_.push(disk);
    }

    bool moveTopTo(Tower& destination) {
        if (disks_.empty()) {
            std::cerr << "Cannot move from an empty tower.\n";
            return false;
        }

        const int disk = disks_.top();
        if (!destination.disks_.empty() && destination.disks_.top() < disk) {
            std::cerr << "Cannot place a larger disk on a smaller disk.\n";
            return false;
        }

        disks_.pop();
        destination.disks_.push(disk);
        std::cout << "Move disk " << disk << " from " << name_
                  << " to " << destination.name_ << '\n';
        return true;
    }

private:
    std::string name_;
    std::stack<int> disks_;
};

class HanoiGame {
public:
    explicit HanoiGame(int diskCount)
        : source_("A"), auxiliary_("B"), destination_("C"), diskCount_(diskCount) {
        for (int disk = diskCount; disk >= 1; --disk) {
            source_.addDisk(disk);
        }
    }

    void solve() {
        moveDisks(diskCount_, source_, destination_, auxiliary_);
    }

private:
    void moveDisks(int count, Tower& source, Tower& destination, Tower& auxiliary) {
        if (count == 0) {
            return;
        }

        moveDisks(count - 1, source, auxiliary, destination);
        source.moveTopTo(destination);
        moveDisks(count - 1, auxiliary, destination, source);
    }

    Tower source_;
    Tower auxiliary_;
    Tower destination_;
    int diskCount_;
};

int main() {
    int diskCount;
    std::cout << "Enter the number of disks: ";
    if (!(std::cin >> diskCount) || diskCount <= 0) {
        std::cerr << "Please enter a positive whole number of disks.\n";
        return 1;
    }

    HanoiGame game(diskCount);
    game.solve();
    return 0;
}
