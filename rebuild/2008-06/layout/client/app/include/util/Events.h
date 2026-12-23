// =============================================================================
// Events.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/util/Events.h
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <vector>
#include "util/standardout.h"

#ifndef EVENTS_H // unfortunately, this is a hack we have to do because of functions defined in headers
#define EVENTS_H

namespace RBX
{
	template<typename Class, typename Event>
	class Notifier;

	struct RaiseRange
	{
	public:
		size_t index;
		size_t upper;
		RaiseRange* previous;
	public:
		void removeIndex(size_t);
	};

	template<typename Class, typename Event>
	class __declspec(novtable) Listener
	{
		friend class Notifier<Class, Event>;

	protected:
		virtual void onEvent(const Class*, Event) = 0;
		Listener& operator=(const Listener&);

		virtual ~Listener()
		{
		}
	};

	template<typename Class, typename Event>
	class __declspec(novtable) Notifier
	{
	private:
		mutable std::vector<Listener<Class, Event>*> listeners;
		mutable RaiseRange* raiseRange;

	protected:
		Notifier(const Notifier&);

		Notifier()
			: listeners(),
			  raiseRange(NULL)
		{
		}

		Notifier& operator=(const Notifier&);

		virtual ~Notifier()
		{
		}

	public:
		void addListener(Listener<Class, Event>* listener) const
		{
			if (std::find(listeners.begin(), listeners.end(), listener) == listeners.end())
			{
				listeners.push_back(listener);
				onAddListener(listener);
			}
		}
		void removeListener(Listener<Class, Event>* listener) const
		{
			std::vector<Listener<Class, Event>*>::iterator iter = std::find(listeners.begin(), listeners.end(), listener);

			if (iter != listeners.end())
			{
				onRemoveListener(listener);
				if (raiseRange)
				{
					raiseRange->removeIndex(std::distance(listeners.begin(), iter));
				}
				listeners.erase(iter);
			}
		}

	protected:
		bool hasListeners() const
		{
			return listeners.size() > 0;
		}

		void raise(Event event, Listener<Class, Event>* listener) const
		{
			try
			{
				listener->onEvent((Class*)this, event);
			}
			catch (std::exception& exp)
			{
				std::string what = exp.what();
				StandardOut::singleton()->print(MESSAGE_WARNING, "Exception caught in onEvent. %s", what.c_str());
			}
		}

		void raise(Event event) const throw()
		{
			RaiseRange range = {0, listeners.size(), raiseRange};
			raiseRange = &range;
			while (range.index < range.upper)
				raise(event, listeners[range.index++]);
			raiseRange = range.previous;
		}

		void raise() const
		{
			raise(Event());
		}

		virtual void onAddListener(Listener<Class, Event>*) const
		{
			return;
		}

		virtual void onRemoveListener(Listener<Class, Event>*) const
		{
			return;
		}
	public:
		template<typename T>
		static void connect(const T& notifier, Listener<Class, Event>* listener)
		{
			if (notifier)
				notifier->Notifier<Class, Event>::addListener(listener);
		}

		template<typename T>
		static void disconnect(const T& notifier, Listener<Class, Event>* listener)
		{
			if (notifier)
				notifier->Notifier<Class, Event>::removeListener(listener);
		}
	};
}

#endif // EVENTS_H
