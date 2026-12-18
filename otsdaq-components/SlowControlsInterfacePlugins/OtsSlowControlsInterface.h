#ifndef OTSDAQ_COMPONENTS_OTSDAQ_COMPONENTS_SLOWCONTROLSINTERFACEPLUGINS_OTSSLOWCONTROLSINTERFACE_H_
#define OTSDAQ_COMPONENTS_OTSDAQ_COMPONENTS_SLOWCONTROLSINTERFACEPLUGINS_OTSSLOWCONTROLSINTERFACE_H_

#include <array>
#include <deque>
#include <map>
#include <mutex>
#include <string>
#include <vector>

#include "otsdaq/NetworkUtilities/ReceiverSocket.h"  // Make sure this is always first because <sys/types.h> (defined in Socket.h) must be first
#include "otsdaq/SlowControlsCore/SlowControlsVInterface.h"
using namespace ots;
//{

class OtsSlowControlsInterface : public SlowControlsVInterface
{
  public:
	OtsSlowControlsInterface(const std::string&       pluginType,
	                         const std::string&       interfaceUID,
	                         const ConfigurationTree& theXDAQContextConfigTree,
	                         const std::string&       controlsConfigurationPath);
	~OtsSlowControlsInterface();

	void initialize();
	void destroy();

	std::vector<std::string /***Name  */> getChannelList();
	std::string                           getList(const std::string& format);
	void                                  subscribe(const std::string& Name);
	void                       subscribeJSON(const std::string& JSONNameString);
	void                       unsubscribe(const std::string& Name);
	std::array<std::string, 4> getCurrentValue(const std::string& Name);
	std::vector<std::vector<std::string>> getChannelHistory(const std::string& Name,
	                                                        int                startTime,
	                                                        int                endTime);
	std::vector<std::vector<std::string>> getLastAlarms(const std::string& Name);
	std::vector<std::vector<std::string>> getAlarmsLog(const std::string& Name);
	std::vector<std::vector<std::string>> checkAlarmNotifications(void);
	std::array<std::string, 9>            getSettings(const std::string& Name);

  private:
	struct Sample
	{
		std::string time_, value_;
	};

	void scanFiles();  // read new lines of aggregate files (throttled)

	std::string                               dataPath_;
	std::mutex                                mutex_;
	time_t                                    lastScan_ = 0;
	std::map<std::string, std::streamoff>     fileOffsets_;  // file -> bytes consumed
	std::map<std::string, std::deque<Sample>> history_;      // channel -> samples
	static const size_t                       MAX_HISTORY_ = 2000;
};

///}
///
#endif  // OTSDAQ_COMPONENTS_OTSDAQ_COMPONENTS_SLOWCONTROLSINTERFACEPLUGINS_OTSSLOWCONTROLSINTERFACE_H_
