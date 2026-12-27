// LoginRenewer.cpp
// Keeps the web login alive by pinging the site periodically.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "LoginRenewer.h"
#include <boost/bind.hpp>
#include <boost/thread/xtime.hpp>
#include <G3D/format.h>
#include "util/Http.h" // datamodel-2008 copy: implicit ~Http (url / additionalHeaders destroyed inline, see 00427480)
#include "util/standardout.h"

CString applicationBaseUrl();

// Returns the keep-alive page URL.
static std::string loginRenewalUrl()
{
	std::string url(applicationBaseUrl());
	url += "/Game/KeepAlivePinger.ashx";
	return url;
}

RBX::worker_thread::work_result renewLogin(std::string);

LoginRenewer::LoginRenewer() : RBX::worker_thread(boost::bind(renewLogin, loginRenewalUrl()), "LoginRenewer") {}

// Pings the page and waits the number of minutes it replies with before repeating.
RBX::worker_thread::work_result renewLogin(std::string url)
{
	int minutes = 5;
	try
	{
		std::string response;
		RBX::Http(url).get(response);
		minutes = atoi(response.c_str());
	}
	catch (std::exception& e)
	{
		std::string message = G3D::format("renewLogin %s failed: %s", url.c_str(), e.what());
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, message.c_str());
	}

	if (minutes <= 0)
		minutes = 1;
	else
		minutes = (std::min)(minutes, 30); // parenthesized: <afxwin.h> defines the min macro

	boost::xtime xt;
	boost::xtime_get(&xt, boost::TIME_UTC);
	xt.sec += minutes * 60;
	boost::thread::sleep(xt);

	return RBX::worker_thread::more;
}
