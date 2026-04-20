#pragma once
#include "net_common.h"

namespace net
{
	template <typename t>
	struct message_header
	{
		t id{};
		uint32_t size = 0; // could be different for different systems
	};

	template <typename t>
	struct message
	{
		message_header<t> header{};
		std::vector <uint8_t> body;

		// returns size of entire message packet in bytes
		size_t size() const
		{
			return sizeof(message_header<t>) + body.size();
		}
	
		friend std::ostream& operator << (std::ostream& os, const message<t>& msg)//Overrides std::cout 
		{
			os << "ID: " << int(msg.header.id) << "Size: " << msg.header.size;
			return os;
		}
	
		//minute 34

		// Pushes any POD-like data into the message buffer
		template <typename DataType>
		friend message<t>& operator << (message<t>& msg, const DataType& data)// Some types cannot be pushed into this
		{
			static_assert(std::is_standard_layout<DataType>::value, "Data is too complex");

			//Cache current size of vector
			size_t i = msg.body.size();
		
			//resize the vector by the size of the daya that is being pushed
			msg.body.resize(msg.body.size() + sizeof(DataType));

			// Physically copy the data into the newly allocated vector space
			std::memcpy(msg.body.data() + i,  &data, sizeof(DataType));

			// recalculate the message size
			msg.header.size = static_cast<uint32_t>(msg.body.size());

			return msg;
		}

		template <typename DataType>
		friend message <t>& operator >> (message<t>& msg, DataType& data)
		{
			static_assert(std::is_standard_layout<DataType>::value, "Data is too complex");

			//cache the location towards the end of the vecor where the pulled data starts
			size_t i = msg.body.size() - sizeof(DataType);

			// Physically copy the data from the vector into the use variable
			std::memcpy(&data, msg.body.data() + i, sizeof(DataType));

			//shrink the vector to remove read bytes and reset end position
			msg.body.resize(i);

			msg.header.size = static_cast<uint32_t>(msg.body.size());

			return msg;
		}

	};

	template <typename t>
	class connection;

	template <typename t>
	struct owned_message
	{
		std::shared_ptr<connection<t>> remote = nullptr;
		message<t> msg;

		friend std::ostream& operator << (std::ostream& os, const owned_message<t>& msg)
		{
			os << msg.msg;
			return os;
		}

	};

}