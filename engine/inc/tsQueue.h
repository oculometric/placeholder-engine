#pragma once
#include "net_common.h"

namespace net
{
	template <typename t>
	class tsQueue
	{
	public:

		/*
		* @brief Functions exactly like a queue, but with mutexes to lock threads to prevent race conditions
		*/
		tsQueue() = default;
		tsQueue(const tsQueue<t>&) = delete;
		virtual ~tsQueue() { clear(); }

	public:
		const t& front()
		{
			std::scoped_lock lock(muxQueue);
			return deqQueue.front();
		}

		const t& back()
		{
			std::scoped_lock lock(muxQueue);
			return deqQueue.back();
		}

		bool empty()
		{
			std::scoped_lock lock(muxQueue);
			return deqQueue.empty();
		}

		size_t count()
		{
			std::scoped_lock lock(muxQueue);
			return deqQueue.size();
		}

		void clear()
		{
			std::scoped_lock lock(muxQueue);
			deqQueue.clear();
		}

		t pop_front()
		{
			std::scoped_lock lock(muxQueue);
			auto t2  = std::move(deqQueue.front());
			deqQueue.pop_front();
			return t2;
		}

		t pop_back()
		{
			std::scoped_lock lock(muxQueue);
			auto t2 = std::move(deqQueue.back());
			deqQueue.pop_back();
			return t2;
		}

		// Adds an item to back of Queue
		void push_back(const t& item)
		{
			std::scoped_lock lock(muxQueue);
			deqQueue.emplace_back(std::move(item));

			std::unique_lock<std::mutex> ul(muxBlocking);
			cvBlocking.notify_one();
		}

		// Adds an item to front of Queue
		void push_front(const t& item)
		{
			std::scoped_lock lock(muxQueue);
			deqQueue.emplace_front(std::move(item));

			std::unique_lock<std::mutex> ul(muxBlocking);
			cvBlocking.notify_one();
		}

		void wait()
		{
			while (empty())
			{
				std::unique_lock<std::mutex> ul(muxBlocking);
				cvBlocking.wait(ul);
			}
		}

	protected:
		std::mutex muxQueue;
		std::deque<t> deqQueue;
		std::condition_variable cvBlocking;
		std::mutex muxBlocking;
	};
}