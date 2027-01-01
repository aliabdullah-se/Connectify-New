#include "user.h"
#include <ctime>

void MessageSystem::resize() {
    // Growth adds one pointer slot without copying message bodies. Each append still visits
    // every earlier pointer.
    Message** temp = new Message*[msgCount + 1];
    for (int i = 0; i < msgCount; i++)
        temp[i] = msg[i];
    delete[] msg;
    msg = temp;
}

bool MessageSystem::sendMessage(User* from, User* to, string text) {
    // A direct message needs two distinct live endpoints before the friendship lookup can
    // begin.
    if (!from || !to || from == to) {
        cout << "invalid users" << endl;
        return false;
    }

    // check connection friends only
    bool connected = false;
    // Friendship is checked by pointer identity here. A separate User object with the same ID
    // would fail this test.
    for (int i = 0; i < from->friendCount; i++) {
        if (from->friends[i] == to) {
            connected = true;
            break;
        }
    }
    if (!connected) {
        cout << "only connected users can message" << endl;
        return false;
    }
    // Allocate space only after validating delivery so rejection leaves the message array
    // unchanged.
    resize();
    msg[msgCount++] = new Message(from->userID, to->userID, text, std::time(nullptr));
    cout << "message sent" << endl;
    return true;
}

bool MessageSystem::sendGroupMessage(User* from, int groupID, const string& text) {
    if (!from || text.empty())
        return false;
    Group* g = groupSystem.findGroup(groupID);
    // Group delivery checks membership in the target group, independently of direct-message
    // friendships.
    if (!g || !GroupSystem::isMember(g, from->userID))
        return false;
    resize();
    // Store a negative recipient ID to distinguish group conversations in shared message storage.
    msg[msgCount++] = new Message(from->userID, -groupID, text, std::time(nullptr));
    return true;
}

void MessageSystem::removeMessagesForGroup(int groupID) {
    // The first kept slots hold surviving messages in their original order.
    // Only that prefix remains live once msgCount is reset.
    int kept = 0;
    for (int i = 0; i < msgCount; i++) {
        // Compare against the encoded group ID to avoid deleting direct messages to a user
        // with the same number.
        if (msg[i]->receiverID == -groupID) {
            delete msg[i];
            continue;
        }
        msg[kept++] = msg[i];
    }
    msgCount = kept;
}

void MessageSystem::viewInbox(User* u) {
    if (u == nullptr)
        return;
    cout << "===== Inbox for " << u->userName << " =====" << endl;
    bool found = false;
    // A positive user ID matches only direct deliveries. Group traffic uses negative receiver
    // IDs.
    for (int i = 0; i < msgCount; i++) {
        if (msg[i]->receiverID == u->userID) {
            cout << "From ID " << msg[i]->senderID << ": " << msg[i]->text << endl;
            found = true;
        }
    }
    if (!found)
        cout << "No messages." << endl;
}
