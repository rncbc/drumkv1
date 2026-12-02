// drumkv1_config.h
//
/****************************************************************************
   Copyright (C) 2012-2026, rncbc aka Rui Nuno Capela. All rights reserved.

   This program is free software; you can redistribute it and/or
   modify it under the terms of the GNU General Public License
   as published by the Free Software Foundation; either version 2
   of the License, or (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License along
   with this program; if not, write to the Free Software Foundation, Inc.,
   51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.

*****************************************************************************/

#ifndef __drumkv1_config_h
#define __drumkv1_config_h

#include "config.h"

#include "drumkv1_presets.h"

#include <QSettings>
#include <QStringList>
#include <QList>

// forward decls.
class drumkv1_programs;
class drumkv1_controls;

class QDir;


//-------------------------------------------------------------------------
// drumkv1_eq_band - parametric EQ band settings.
// Band types are fixed by position: low=LoShelf, mid=Peak, high=HiShelf.
//

struct drumkv1_eq_band
{
	float freq;  // Hz          — band center/shelf frequency
	float q;     // Q factor    — bandwidth / resonance
	float gain;  // dB  -70..+6 — band gain (0 = unity/flat)
};


//-------------------------------------------------------------------------
// drumkv1_eq_preset - Named EQ preset slot (index 2+).
//

struct drumkv1_eq_preset
{
	QString name;         // user-visible label for the preset slot

	float attack;         // compressor atack time (millseconds)
	float release;        // compressor release time (ms)

	drumkv1_eq_band low;  // Peak (low-band EQ)
	drumkv1_eq_band mid;  // LoShelf (mid-band EQ)
	drumkv1_eq_band high; // HiShelf (high-band EQ)
};


//-------------------------------------------------------------------------
// drumkv1_config - Prototype settings class (singleton).
//

class drumkv1_config : public QSettings
{
public:

	// Constructor.
	drumkv1_config();

	// Default destructor.
	~drumkv1_config();

	// Default options...
	QString sPreset;
	QString sPresetDir;
	QString sSampleDir;

	// Knob behavior modes.
	int iKnobDialMode;
	int iKnobEditMode;

	// Special time-formatted spinbox option.
	int iFrameTimeFormat;

	// Default randomize factor (percent).
	float fRandomizePercent;

	// Whether to display GM Standard drum-note/key names.
	bool bUseGMDrumNames;

	// Special persistent options.
	bool bControlsEnabled;
	bool bProgramsEnabled;
	bool bProgramsPreview;
	bool bPresetsPreview;
	bool bUseNativeDialogs;
	// Run-time special non-persistent options.
	bool bDontUseNativeDialogs;

	// Custom color palette/widget style themes.
	QString sCustomColorTheme;
	QString sCustomStyleTheme;

	// Micro-tuning options.
	bool    bTuningEnabled;
	float   fTuningRefPitch;
	int     iTuningRefNote;
	QString sTuningScaleDir;
	QString sTuningScaleFile;
	QString sTuningKeyMapDir;
	QString sTuningKeyMapFile;

	// Presets database.
	drumkv1_presets presets;

	// Singleton instance accessor.
	static drumkv1_config *getInstance();

	// Preset utility methods.
	QString presetFile(const QString& sPreset);
	void setPresetFile(const QString& sPreset, const QString& sPresetFile);
	void removePreset(const QString& sPreset);

	// Presets utility methods.
	void loadPresets();
	void savePresets();

	static void importPresets(
		const QString& sFilename,
		drumkv1_presets *pPresets);
	static void exportPresets(
		const QString& sFilename,
		drumkv1_presets *pPresets);

	// Programs utility methods.
	void loadPrograms(drumkv1_programs *pPrograms);
	void savePrograms(drumkv1_programs *pPrograms);

	// Controllers utility methods.
	void loadControls(drumkv1_controls *pControls);
	void saveControls(drumkv1_controls *pControls);

	// DYN1_COMPRESS value used by default for new voices
	// (index 0=Off, 1=Legacy, 2+=custom slot)
	int iDefaultEQPreset;

	QList<drumkv1_eq_preset> eq_presets;

	void loadEQPresets();
	void saveEQPresets();

protected:

	// Absolute/relative path functors.
	struct MapPath
	{
		virtual QString operator()(const QString& sPath) const
			{ return sPath; }
	};

	static void loadPresets(
		QSettings *pSettings,
		drumkv1_presets *pPresets,
		const MapPath& mapPath = MapPath());
	static void savePresets(
		QSettings *pSettings,
		drumkv1_presets *pPresets,
		const MapPath& mapPath = MapPath());

	static int loadPresetsConf(
		QSettings *pSettings,
		drumkv1_presets *pPresets);
	static int loadPresetsConfDir(
		drumkv1_presets *pPresets,
		const QDir& dir, QStringList& confs);

	void clearPrograms();
	void clearControls();

	// Explicit I/O methods.
	void load();
	void save();

private:

	// The singleton instance.
	static drumkv1_config *g_pSettings;
};


#endif	// __drumkv1_config_h

// end of drumkv1_config.h
