// Lighting.h
// Declares Lighting.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8tree/Instance.h"
#include "v8tree/Service.h"
#include <GLG3D/LightingParameters.h>
#include <G3D/Color4.h>
#include <boost/date_time/posix_time/posix_time_types.hpp>

namespace RBX
{
	namespace ViewNew { class ViewRbxGfx; class ViewG3D; }
	class Sky;

	extern char sLighting[];

	class Lighting
		: public DescribedCreatable<Lighting, Instance, sLighting>,
		  public Service
	{
		// INFERRED access relationship; 004dab50 directly reads the proven lighting fields.
		friend class ViewNew::ViewRbxGfx;
		// INFERRED access relationship; 004dbf00 ViewG3D::suppressSkybox reads clearColor +0x244 directly.
		friend class ViewNew::ViewG3D;
	private:
		G3D::LightingParameters skyParameters;          // +0x130
		G3D::Color3 ambientTop;                         // +0x228
		G3D::Color3 ambientBottom;                      // +0x234
		bool hasSky;                                    // +0x240
		G3D::Color4 clearColor;                         // +0x244
		G3D::Color4 shadowColor;                        // +0x254
		boost::posix_time::time_duration timeOfDay;     // +0x268
		G3D::Color3 colorShiftTop;                      // +0x270 (ColorShift_Top)
		G3D::Color3 colorShiftBottom;                   // +0x27c (ColorShift_Bottom)
		float brightness;                               // +0x288 (Brightness)
		G3D::Color3 ambient;                            // +0x28c (Ambient)
		G3D::Color3 mainDiffuse;                        // +0x298
		G3D::Color3 mainSpecular;                       // +0x2a4
		G3D::Color3 fillDiffuse;                        // +0x2b0
		G3D::Color3 fillSpecular;                       // +0x2bc
		G3D::Color3 fillScale;                          // +0x2c8
	public:
		boost::shared_ptr<Sky> sky;                     // +0x2d4

	public:
		// SignalDesc ctor 005e1490 ("LightingChanged", "skyboxChanged"); initializer 007f69b0, atexit 007ff8c0.
		static Reflection::SignalDesc<Lighting, void(bool)> event_LightingChanged;   // 0097a88c

	public:
		Lighting();                                     // 005e1a40

	public:
		void replaceSky(Sky* newSky);                   // 005e0650

		// Inline const getters (donor shape). Readers: ViewRbxGfx::suppressSkybox 004d9c90 reads skyParameters +0x130,
		// ambientTop +0x228, ambientBottom +0x234, clearColor +0x244 and shadowColor +0x254.
		const G3D::LightingParameters& getSkyParameters() const { return skyParameters; }
		G3D::Color3 getAmbientTop() const { return ambientTop; }
		G3D::Color3 getAmbientBottom() const { return ambientBottom; }
		G3D::Color4 getClearColor() const { return clearColor; }
		G3D::Color4 getShadowColor() const { return shadowColor; }
		// 005df4a0 (placeholder name in the registry): the Color3 getter the "ShadowColor" PropDescriptor 0097aa58
		// (initializer 007f6b40) binds; copies +0x254..+0x25c into the returned Color3 (ret 4). Named after the
		// donor getClearColor3 pattern; the original name is not recorded.
		G3D::Color3 getShadowColor3() const { return G3D::Color3(shadowColor.r, shadowColor.g, shadowColor.b); }

		// 005e2030 (placeholder name in the registry): compares/stores the Color4 at +0x254, raises the "ShadowColor"
		// PropDescriptor 0097aa58 (initializer 007f6b40), fires event_LightingChanged(false), then
		// RunService::invalidateRunViews. Named after the field it writes.
		void setShadowColor(G3D::Color4 value);
		// 005e2540: registry name ?setClearColor3@Lighting@RBX@@QAEXVColor3@G3D@@@Z (a relocation-derived name; the
		// binary binds it as the setter of the "ShadowColor" PropDescriptor 007f6b40). Calls 005e2030 with alpha 1.
		void setClearColor3(G3D::Color3 value);
		// 005e2570 (placeholder name in the registry): normalises total_seconds() modulo 86400, stores timeOfDay
		// (+0x268) and skyParameters.setTime 007b59b0, raises the "TimeOfDay" PropDescriptor 0097a91c (prop_Time,
		// initializer 007f69d0), fires event_LightingChanged(false), then RunService::invalidateRunViews.
		void setTime(const boost::posix_time::time_duration& value);
		void setTimeStr(const std::string& value);      // 005e2730 (prop_Time setter: duration_from_string 005e0c20)
		void setMinutesAfterMidnight(double value);     // 005e26e0
		// 005df490 / 005e2670 (registry placeholders): getter and setter of the "GeographicLatitude" PropDescriptor 0097a9f8
		// (initializer 007f6a10): skyParameters.geoLatitude (+0x130 + 0xf4). The setter raises the property, fires
		// event_LightingChanged(false), then RunService::invalidateRunViews 00555350. Donor Lighting.h names.
		float getGeographicLatitude() const;            // 005df490
		void setGeographicLatitude(float value);        // 005e2670

		// INFERRED: decorated registry name ?setAmbient@Lighting@RBX@@QAEXVColor3@G3D@@@Z 005e2490 stores the Color3 at
		// ambient +0x28c, raises its property and fires event_LightingChanged.
		void setAmbient(G3D::Color3 value);
		// Registry names ?setAmbientTop@ 005e22c0 and ?setAmbientBottom@ 005e2370 are refuted by the assembly: both bodies
		// write the ColorShift groups (+0x270 / +0x27c), not ambientTop +0x228 / ambientBottom +0x234. Declared as
		// ColorShift setters below; setAmbientTop/Bottom are kept only so existing names do not change.
		void setAmbientTop(G3D::Color3 value);
		void setAmbientBottom(G3D::Color3 value);
		// INFERRED: 005e22c0 / 005e2370 store colorShiftTop +0x270 / colorShiftBottom +0x27c, raise desc 0097a900 / 0097a99c,
		// fire event_LightingChanged(false), then RunService::invalidateRunViews. Getters are the descriptor getters (inferred).
		void setColorShiftTop(G3D::Color3 value);
		void setColorShiftBottom(G3D::Color3 value);
		G3D::Color3 getColorShiftTop() const { return colorShiftTop; }
		G3D::Color3 getColorShiftBottom() const { return colorShiftBottom; }
		float getBrightness() const { return brightness; }
		void setBrightness(float value);                // 005e2420

		G3D::Vector3 getMoonPosition();                 // 005df4d0
		G3D::Vector3 getSunPosition();                  // 005df500
		float getMoonPhase();                           // 005df480
		double getMinutesAfterMidnight();               // 005e0610
		std::string getTimeStr() const;                 // 005e0be0

	protected:
		virtual bool askAddChild(const Instance* instance) const;   // 005df530
		virtual void onChildAdded(Instance* child);                  // 005e2160
		virtual void onChildRemoving(Instance* child);               // 005e2100
		virtual void onChildChanged(Instance* instance, const PropertyChanged& event);   // 005e2260

	private:
		void fireLightingChanged(bool value)            // inline in 005e2100 / 005e2160 / 005e2260
		{
			event_LightingChanged.fire(this, value);
		}
	public:
		G3D::Color3 getAmbient() const;   // INFERRED (header-add): evidence: ?getAmbient@Lighting@RBX@@QBE?AVColor3@G3D@@XZ - byte-proved by 004d6ff0
	};
}
