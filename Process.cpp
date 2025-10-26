// // some smart pointer typedef's
// class Process;
// typedef shared_ptr<Process> StrongProcessPtr;
// typedef weak_ptr<Process> WeakProcessPtr;



// class Process
// {
// public:
//     enum State
//     {
//         // Processes that are neither dead nor alive
//         UNINITIALIZED = 0,
//         REMOVED, // removed from the process list but not destroyed; 
//                 // this can happen when a process that is already running
//                 // is parented to another process.
//         RUNNING, // initialized and running.
//         PAUSED, // initialized but paused
//         SUCCEEDED, // completed successfully
//         FAILED, // failed to complete
//         ABORTED, // aborted; may not have started
//     };
//     private:
//     /* data */
//     State m_state; // current state of the process
//     StrongProcessPtr m_pChild; // the child process, if any
    
// public:
//     // construction
//     Process(void);
//     virtual ~Process(void);

//     protected:
//     // interface; these functions should be overridden by the subclass as needed
//     virtual void VOnInit(void){m_state = RUNNING;}
//     virtual void VOnUpdate(unsigned long deltaMs) = 0;
//     virtual void VOnSuccess(void){}
//     virtual void VOnFail(void){}
//     virtual void VOnAbort(void){}

// public:
//     // Functions for ending the process.
//     inline void Succeed(void);
//     inline void Fail(void);

//     // pause
//     inline void Pause(void);
//     inline void UnPause(void);

//     // accessors
//     State GetState(void) const { return m_state; }
//     bool IsAlive(void) const { return (m_state == RUNNING || m_state == PAUSED); }
//     bool IsDead(void) const
//     {
//         return (m_state == SUCCEEDED || m_state == FAILED || m_state == ABORTED);
//     }
//     bool IsRemoved(void) const { return (m_state == REMOVED); }
//     bool IsPaused(void) const { return (m_state == PAUSED); }

//     // child functions
//     inline void AttachChild(StrongProcessPtr pChild);
//     StrongProcessPtr RemoveChild(void); // releases ownership of child
//     StrongProcessPtr PeekChild(void) { return m_pChild; } // doesn't release ownership of child

// private:
//     void SetState(State newState) {
//         m_state = newState;
//     }


// };

// Process::Process(/* args */)
// {
// }

// Process::~Process()
// {
// }
