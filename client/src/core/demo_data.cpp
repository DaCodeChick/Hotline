#include "core/demo_data.h"

namespace HotlineConnect {

DemoData::DemoData(QObject *parent)
    : QObject(parent)
{
    initializeDemoData();
}

const DemoRoom* DemoData::findRoom(const QString &roomId) const
{
    for (const auto &room : m_rooms) {
        if (room.id == roomId) {
            return &room;
        }
    }
    return nullptr;
}

void DemoData::initializeDemoData()
{
    // Demo Room 1: General
    DemoRoom general;
    general.id = "!demo_general:localhost";
    general.name = "General";
    general.topic = "Welcome to Hotline Connect! This is demo mode - no real Matrix server connection.";
    general.members = {"@alice:localhost", "@bob:localhost", "@charlie:localhost", "@you:localhost"};
    
    auto now = QDateTime::currentDateTime();
    
    general.messages = {
        {"@alice:localhost", "Alice", "Welcome to Hotline Connect demo mode!", now.addSecs(-3600)},
        {"@bob:localhost", "Bob", "This is a demonstration of the Qt 6 Matrix client.", now.addSecs(-3400)},
        {"@alice:localhost", "Alice", "You can see rooms, messages, and members, but nothing is sent to a real server.", now.addSecs(-3200)},
        {"@charlie:localhost", "Charlie", "Try clicking on different rooms to see how the interface works!", now.addSecs(-2800)},
        {"@you:localhost", "You", "This is amazing! The native Qt interface feels so smooth.", now.addSecs(-2400)},
        {"@alice:localhost", "Alice", "Right? No more WebView overhead!", now.addSecs(-2000)},
        {"@bob:localhost", "Bob", "When you're ready, just log in with a real Matrix account to connect to the network.", now.addSecs(-1800)},
    };
    
    m_rooms.append(general);
    
    // Demo Room 2: Development
    DemoRoom dev;
    dev.id = "!demo_dev:localhost";
    dev.name = "Development";
    dev.topic = "Technical discussions about Qt/C++ and Matrix development";
    dev.members = {"@alice:localhost", "@bob:localhost", "@you:localhost"};
    
    dev.messages = {
        {"@bob:localhost", "Bob", "The Qt port is coming along nicely!", now.addSecs(-7200)},
        {"@alice:localhost", "Alice", "Using libQuotient was definitely the right choice.", now.addSecs(-6800)},
        {"@bob:localhost", "Bob", "Agreed. The API is clean and well-documented.", now.addSecs(-6400)},
        {"@you:localhost", "You", "How's the performance compared to Tauri?", now.addSecs(-6000)},
        {"@alice:localhost", "Alice", "Much better! Native widgets use less memory and no Wayland crashes.", now.addSecs(-5600)},
        {"@bob:localhost", "Bob", "Plus we get proper system integration for free.", now.addSecs(-5200)},
    };
    
    m_rooms.append(dev);
    
    // Demo Room 3: Random
    DemoRoom random;
    random.id = "!demo_random:localhost";
    random.name = "Random";
    random.topic = "Off-topic discussions and memes";
    random.members = {"@alice:localhost", "@bob:localhost", "@charlie:localhost", "@you:localhost"};
    
    random.messages = {
        {"@charlie:localhost", "Charlie", "Anyone else excited about C++26?", now.addSecs(-4800)},
        {"@alice:localhost", "Alice", "I'm still learning C++23! 😅", now.addSecs(-4400)},
        {"@bob:localhost", "Bob", "std::print() is my favorite addition", now.addSecs(-4000)},
        {"@charlie:localhost", "Charlie", "What about ranges? Game changer!", now.addSecs(-3600)},
        {"@you:localhost", "You", "I just want modules to be stable everywhere...", now.addSecs(-3200)},
    };
    
    m_rooms.append(random);
    
    // Demo Room 4: Announcements
    DemoRoom announcements;
    announcements.id = "!demo_announcements:localhost";
    announcements.name = "Announcements";
    announcements.topic = "Important updates and releases";
    announcements.members = {"@alice:localhost", "@you:localhost"};
    
    announcements.messages = {
        {"@alice:localhost", "Alice", "🎉 Hotline Connect 2.0 Qt Rewrite Released!", now.addSecs(-86400)},
        {"@alice:localhost", "Alice", "Major changes:\n• Complete rewrite in Qt 6/C++\n• Native widgets (no more WebView!)\n• Fixed Wayland crashes\n• Better performance", now.addSecs(-86200)},
        {"@alice:localhost", "Alice", "Try it out and report any bugs you find.", now.addSecs(-86000)},
    };
    
    m_rooms.append(announcements);
}

} // namespace HotlineConnect
