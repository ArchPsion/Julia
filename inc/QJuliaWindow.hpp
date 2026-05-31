#ifndef __Q_JULIA_WINDOW_HPP__
#define __Q_JULIA_WINDOW_HPP__

class QJuliaEngine;
class QLineEdit;

// Qt Libraries
#include <QMainWindow>

class QJuliaWindow : public QMainWindow
{
	Q_OBJECT
	
	private:
	
		QJuliaEngine*		juliaEngine	= nullptr;
	
		QLineEdit*		coreEntry	= nullptr;
		QLineEdit*		durationEntry	= nullptr;
		QLineEdit*		frameRateEntry	= nullptr;
		QLineEdit*		heightEntry	= nullptr;
		QLineEdit*		widthEntry	= nullptr;
	
	private slots:
	
		void			compute(void);
	
	public:
	
					QJuliaWindow(void);
};

#endif
