#pragma once
// Tiny blocking TCP line client. Kept free of Geode/Windows headers on purpose
// (winsock2.h and windows.h don't mix well), so only net.cpp touches sockets.
#include <string>
#include <utility>

class FlyNet {
public:
    FlyNet() = default;
    ~FlyNet() { close(); }
    FlyNet(FlyNet const&) = delete;
    FlyNet& operator=(FlyNet const&) = delete;

    bool connect(std::string const& host, int port);
    // Take over another client's connection (used to hand a socket over from the background connect thread).
    void takeFrom(FlyNet& o) {
        close();
        m_sock = o.m_sock;
        m_buf = std::move(o.m_buf);
        o.m_sock = -1;
        o.m_buf.clear();
    }
    bool connected() const { return m_sock != -1; }
    bool sendLine(std::string const& line);
    // Waits up to timeoutMs for one full line (without the newline). False on timeout/disconnect.
    bool recvLine(std::string& out, int timeoutMs);
    void close();

private:
    long long m_sock = -1;
    std::string m_buf;
};
