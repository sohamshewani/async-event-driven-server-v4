```cpp
#ifndef KEKAB_CASE_SYSTEM_NAME_HPP
#define KEKAB_CASE_SYSTEM_NAME_HPP

#include <functional>
#include <unordered_map>
#include <memory>

namespace kebab_case_system_name {
    class EventLoop;
    class Channel;
    class Acceptor;
    class ThreadPool;

    // Forward declarations
    class EventLoop;
    class Channel;
    class Acceptor;
    class ThreadPool;

    // Event types
    enum class EventType {
        NONE,
        READ,
        WRITE
    };

    // Event callback
    using EventCallback = std::function<void(EventLoop* loop, Channel* channel) >;

    // Channel state
    enum class ChannelState {
        UNKNOWN,
        CONNECTED,
        DISCONNECTED
    };

    // Channel class
    class Channel {
    public:
        Channel(EventLoop* loop, int fd);
        ~Channel();

        void handleEvent(int events);
        void set_read_callback(EventCallback cb) { read_callback_ = cb; }
        void set_write_callback(EventCallback cb) { write_callback_ = cb; }
        void set_close_callback(EventCallback cb) { close_callback_ = cb; }

        ChannelState state() const { return state_; }

    private:
        EventLoop* loop_;
        int fd_;
        ChannelState state_;
        EventCallback read_callback_;
        EventCallback write_callback_;
        EventCallback close_callback_;
    };

    // Acceptor class
    class Acceptor : public std::enable_shared_from_this<Acceptor> {
    public:
        Acceptor(EventLoop* loop, const std::string& ip, uint16_t port);
        ~Acceptor();

        void listen();
        void handleRead();

    private:
        EventLoop* loop_;
        std::shared_ptr<Channel> channel_;
    };

    // ThreadPool class
    class ThreadPool {
    public:
        ThreadPool(size_t thread_count);
        ~ThreadPool();

        void start();
        void addTask(std::function<void()> task);

    private:
        struct ThreadPoolTask {
            std::function<void()> task;
            ThreadPoolTask(std::function<void()> t) : task(t) {};
        };

        std::vector<std::thread> threads_;
        std::queue<ThreadPoolTask> tasks_;
        std::mutex mutex_;
        std::condition_variable condition_;
        bool stop_;
    };

    // EventLoop class
    class EventLoop {
    public:
        EventLoop();
        ~EventLoop();

        void loop();
        void quit();
        void runInLoop(std::function<void()> cb);

        void addChannel(Channel* channel);
        void removeChannel(Channel* channel);
        void updateChannel(Channel* channel);

        int fd() const { return fd_; }

    private:
        int fd_;
        bool looping_;
        std::unordered_map<int, std::shared_ptr<Channel>> channels_;
        std::vector<Channel*> active_channels_;
        std::mutex channels_mutex_;
        std::vector<Channel*> inactive_channels_;
        std::condition_variable active_channels_cv_;
    };

}

#endif
