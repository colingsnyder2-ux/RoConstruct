#pragma once
#include "util/UIEvent.h"

namespace RBX
{
	class IDataState;
	class GuiTarget;

	class GuiEvent : public UIEvent
	{
	public:
		IDataState* iDataState;
	  
	public:
		GuiEvent(const UIEvent&, IDataState*);
	};

	class GuiResponse
	{
	private:
		enum ResponseType
		{
			NOT_USED,
			USED,
			USED_AND_FINISHED
		};

	private:
		ResponseType response;
		GuiTarget* target;
	  
	private:
		GuiResponse(ResponseType response, GuiTarget* target)
			: response(response),
			  target(target)
		{
		}
		GuiResponse(ResponseType response)
			: response(response),
			  target(NULL)
		{
		}
	public:
		bool wasUsed()
		{
			return response != NOT_USED;
		}
		bool wasNotUsed()
		{
			return response == NOT_USED;
		}
		bool wasFinished()
		{
			return response == USED_AND_FINISHED;
		}
		GuiTarget* getTarget()
		{
			return target;
		}
	  
	public:
		static GuiResponse notUsed()
		{
			return GuiResponse(NOT_USED);
		}
		static GuiResponse used(GuiTarget* target)
		{
			return GuiResponse(USED, target);
		}
		static GuiResponse used()
		{
			return GuiResponse(USED);
		}
		static GuiResponse finished()
		{
			return GuiResponse(USED_AND_FINISHED);
		}
	};

	class GuiTarget
	{
	public:
		virtual GuiResponse process(const GuiEvent& guiEvent)
		{
			return GuiResponse::notUsed();
		}
	};
}
// 2008-06 native header port of rbxgs App/include/gui/GuiEvent.h (2007 text). Kept only because every dependent exact native unit
// compiles to an identical object with it in native-headers (proof: work/donorfree-route/header_port3_proof.json).
