class Ghost;

class IGhostState
{
public:
	virtual ~IGhostState() = default;
	virtual void OnEnter(Ghost* ghost) = 0;
	virtual void Execute(Ghost* ghost) = 0;
	virtual void OnExit(Ghost* ghost) = 0;
};
