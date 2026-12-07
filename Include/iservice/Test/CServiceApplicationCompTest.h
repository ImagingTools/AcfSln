// SPDX-License-Identifier: LGPL-2.1-or-later OR GPL-2.0-or-later OR GPL-3.0-or-later OR LicenseRef-ACF-Commercial
#pragma once


// Qt includes
#include <QtCore/QObject>
#include <QtTest/QtTest>

// ACF includes
#include <itest/CStandardTestExecutor.h>


/**
	Test of iservice::CServiceApplicationComp: the key \c -e (\c -exec) runs the application in the foreground on every system, a run
	without a key is a service on Windows.
*/
class CServiceApplicationCompTest: public QObject
{
	Q_OBJECT

private Q_SLOTS:
	void ForegroundRunTest_data();
	void ForegroundRunTest();
	void RunWithoutKeyTest();
};


