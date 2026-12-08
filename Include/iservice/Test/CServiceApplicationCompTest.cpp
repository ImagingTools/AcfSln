// SPDX-License-Identifier: LGPL-2.1-or-later OR GPL-2.0-or-later OR GPL-3.0-or-later OR LicenseRef-ACF-Commercial
#include <iservice/Test/CServiceApplicationCompTest.h>


// STL includes
#include <vector>

// ACF includes
#include <ibase/IApplication.h>
#include <icomp/CComponentBase.h>
#include <icomp/TSimComponentWrap.h>

// ACF-Solutions includes
#include <iservice/CServiceApplicationComp.h>


namespace
{


/**
	The name of the service of the test. The service control manager of Windows takes no name with a slash, so this service can be
	neither installed nor started: a run that goes to the service control manager fails and leaves nothing on the computer, also when
	the test has the rights of an administrator (on a build agent).
*/
constexpr const char* s_serviceName = "AcfSln/ServiceApplicationTest";

/**
	The exit code of the application of the test: the service component returns it only when it runs the application.
*/
constexpr int s_applicationExitCode = 42;


/**
	The application of the test: it only counts its runs.
*/
class CCountingApplicationComp:
			public icomp::CComponentBase,
			public ibase::IApplication
{
public:
	using BaseClass = icomp::CComponentBase;

	I_BEGIN_COMPONENT(CCountingApplicationComp);
		I_REGISTER_INTERFACE(ibase::IApplication);
	I_END_COMPONENT;

	int GetExecutionCount() const
	{
		return m_executionCount;
	}

	// reimplemented (ibase::IApplication)
	virtual bool InitializeApplication(int /*argc*/, char** /*argv*/) override
	{
		return true;
	}

	virtual int Execute(int /*argc*/, char** /*argv*/) override
	{
		++m_executionCount;

		return s_applicationExitCode;
	}

	virtual QString GetHelpText() const override
	{
		return QString();
	}

	virtual QStringList GetApplicationArguments() const override
	{
		return QStringList();
	}

private:
	int m_executionCount = 0;
};


/**
	The service component with the application of the test.
*/
struct SServiceApplication
{
	SServiceApplication()
	{
		application->InitComponent();

		service.SetRef("ApplicationInstance", application);
		service.SetStringAttr("ServiceName", QString::fromLatin1(s_serviceName));
		service.InitComponent();
	}

	/**
		Execute the service component as \c main() of a program does: the arguments are the name of the program and \a key, if it is
		not empty.
		\return	The exit code of the run.
	*/
	int Execute(const QByteArray& key)
	{
		std::vector<QByteArray> arguments = {QByteArrayLiteral("iserviceTest")};
		if (!key.isEmpty()){
			arguments.push_back(key);
		}

		std::vector<char*> argv;
		argv.reserve(arguments.size());
		for (QByteArray& argument : arguments){
			argv.push_back(argument.data());
		}

		return service.Execute(static_cast<int>(argv.size()), argv.data());
	}

	icomp::TSimSharedComponentPtr<CCountingApplicationComp> application;
	icomp::TSimComponentWrap<iservice::CServiceApplicationComp> service;
};


} // namespace


// private slots

void CServiceApplicationCompTest::ForegroundRunTest_data()
{
	QTest::addColumn<QByteArray>("key");

	QTest::newRow("-e") << QByteArrayLiteral("-e");
	QTest::newRow("-exec") << QByteArrayLiteral("-exec");
}


void CServiceApplicationCompTest::ForegroundRunTest()
{
	QFETCH(QByteArray, key);

	SServiceApplication serviceApplication;

	const int exitCode = serviceApplication.Execute(key);

	// The application runs right here, as a program. On Windows this does not depend on an installed service or on the rights of an
	// administrator
	QCOMPARE(serviceApplication.application->GetExecutionCount(), 1);
	QCOMPARE(exitCode, s_applicationExitCode);

#ifdef Q_OS_WIN
	// The run does not use the service control manager: no service object is made
	QVERIFY(QtServiceBase::instance() == nullptr);
#endif
}


void CServiceApplicationCompTest::RunWithoutKeyTest()
{
	SServiceApplication serviceApplication;

	const int exitCode = serviceApplication.Execute(QByteArray());

#ifdef Q_OS_WIN
	// Without a key the program is a service of Windows: it installs and starts its service instead of running the application here.
	// The service of the test cannot be installed, so the run fails, and the output of the test says that the service could not be
	// installed
	QCOMPARE(serviceApplication.application->GetExecutionCount(), 0);
	QVERIFY(exitCode != s_applicationExitCode);
#else
	// The other systems start their services themselves: the program always runs the application
	QCOMPARE(serviceApplication.application->GetExecutionCount(), 1);
	QCOMPARE(exitCode, s_applicationExitCode);
#endif
}


I_ADD_TEST(CServiceApplicationCompTest);


