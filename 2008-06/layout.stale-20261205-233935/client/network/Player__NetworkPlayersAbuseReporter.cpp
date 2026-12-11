// =============================================================================
// Player__NetworkPlayersAbuseReporter.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/Player__NetworkPlayersAbuseReporter.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "Network/Players.h"
#include "Network/Player.h"
#include "v8xml/XmlElement.h"
#include "v8xml/XmlSerializer.h"
#include "util/Http.h"
#include "util/standardout.h"
#include <boost/bind.hpp>
#include <algorithm>
#include <sstream>

static void writeMessage(const RBX::Network::AbuseReport::Message& msg, XmlElement* messages)
{
	XmlElement* message = messages->addChild(RBX::Name::declare("message", -1));
	message->setValue(msg.text);
	message->addAttribute(RBX::Name::declare("userID", -1), msg.userID);
	message->addAttribute(RBX::Name::declare("guid", -1), msg.guid); // "guid" 00822700, addAttribute<std::string> 00497120
}

namespace RBX
{
	namespace Network
	{
		void AbuseReport::addMessage(const ChatMessage& cm)
		{
			int userID = cm.source ? cm.source->getUserID() : 0;
			Message m = {userID, cm.message, cm.time};
			messages.push_back(m);
		}

		worker_thread::work_result AbuseReporter::processRequests(boost::shared_ptr<data> _data, std::string abuseUrl)
		{
			try
			{
				AbuseReport r;

				{
					boost::mutex::scoped_lock lock(_data->requestSync);
					if (_data->queue.empty())
						return worker_thread::done;
					r = _data->queue.front();
				}

				std::stringstream body;

				{
					TextXmlWriter writer(body);
					XmlElement root(Name::declare("report", -1));
					root.addAttribute(Name::declare("userID", -1), r.submitterID);

					root.addChild(new XmlElement(Name::declare("comment", -1), r.comment));
					XmlElement* messages = root.addChild(new XmlElement(Name::declare("messages", -1)));
					std::for_each(r.messages.begin(), r.messages.end(), boost::bind(writeMessage, _1, messages));
					writer.serialize(&root);

					body.flush();
				}

				std::string response;

				Http(abuseUrl).post(body, false, response);
				StandardOut::singleton()->print(MESSAGE_INFO, "Posted abuse report to %s", abuseUrl.c_str());
			}
			catch (std::exception& e)
			{
				StandardOut::singleton()->print(MESSAGE_WARNING, "Unable to post abuse report to %s. %s", abuseUrl.c_str(), e.what());
			}

			{
				boost::mutex::scoped_lock lock(_data->requestSync);
				_data->queue.pop();
			}

			return worker_thread::more;
		}
	}
}
