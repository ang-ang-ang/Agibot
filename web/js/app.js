/**
 * 主应用逻辑
 */

class CoRobotApp {
    constructor() {
        this.currentMode = 'service_policy_task';
        this.refreshInterval = 1000; // 1秒刷新一次
        this.intervalId = null;
        this.isConnected = false;
        
        // 相机相关
        this.cameraEnabled = false;
        this.cameraIntervalId = null;
        this.cameraRefreshRate = 500; // 500ms 刷新一次相机图像
        this.selectedCamera = '';
        this.cameraAbortController = null; // 用于取消相机请求
        
        this.initElements();
        this.initEventListeners();
        this.startAutoRefresh();
    }

    /**
     * 初始化 DOM 元素引用
     */
    initElements() {
        // 状态指示器
        this.statusDot = document.getElementById('status-dot');
        this.statusText = document.getElementById('status-text');
        
        // 版本信息相关元素
        this.versionBtn = document.getElementById('version-btn');
        this.versionModal = document.getElementById('version-modal');
        this.closeVersionModal = document.getElementById('close-version-modal');
        this.footerVersion = document.getElementById('footer-version');
        
        // 模式按钮
        this.modeButtons = document.querySelectorAll('.mode-btn');
        
        // 控制按钮
        this.startBtn = document.getElementById('start-btn');
        this.resetBtn = document.getElementById('reset-btn');
        this.stopBtn = document.getElementById('stop-btn');
        
        // 底盘控制按钮
        this.chassisEnableBtn = document.getElementById('chassis-enable-btn');
        this.chassisDisableBtn = document.getElementById('chassis-disable-btn');
        
        // 状态显示
        this.appStatusEl = document.getElementById('app-status');
        this.currentModeEl = document.getElementById('current-mode');
        this.instanceRunningEl = document.getElementById('instance-running');
        this.currentConfigEl = document.getElementById('current-config');
        this.lastErrorContainer = document.getElementById('last-error-container');
        this.lastErrorEl = document.getElementById('last-error');
        
        // 日志容器
        this.logContainer = document.getElementById('log-container');
        
        // 相机相关元素
        this.cameraSelect = document.getElementById('camera-select');
        this.toggleCameraBtn = document.getElementById('toggle-camera-btn');
        this.cameraImage = document.getElementById('camera-image');
        this.cameraContainer = document.getElementById('camera-container');
        this.cameraInfo = document.getElementById('camera-info');
        this.cameraRefreshRateEl = document.getElementById('camera-refresh-rate');
        this.cameraLastUpdateEl = document.getElementById('camera-last-update');
        
        // 配置相关元素
        this.toggleConfigBtn = document.getElementById('toggle-config-btn');
        this.configPanel = document.getElementById('config-panel');
        this.loadConfigBtn = document.getElementById('load-config-btn');
        this.saveConfigBtn = document.getElementById('save-config-btn');
        this.saveAndReloadBtn = document.getElementById('save-and-reload-btn');
        
        // Remote Env 配置
        this.remoteEnvConfig = document.getElementById('remote-env-config');
        this.remoteEnvHost = document.getElementById('remote-env-host');
        this.remoteEnvPort = document.getElementById('remote-env-port');
        
        // Service Policy Task 配置
        this.servicePolicyTaskConfig = document.getElementById('service-policy-task-config');
        this.policyHost = document.getElementById('policy-host');
        this.policyPort = document.getElementById('policy-port');
        this.taskPrompt = document.getElementById('task-prompt');
        this.taskStepInterval = document.getElementById('task-step-interval');
        this.taskMaxSteps = document.getElementById('task-max-steps');
        
        // Atomic Skills 配置
        this.atomicSkillsConfig = document.getElementById('atomic-skills-config');
        this.skillsList = document.getElementById('skills-list');
        this.addSkillBtn = document.getElementById('add-skill-btn');
        
        // 技能节点数据
        this.skills = [];
        // 相机配置元素
        this.cameraCheckboxes = {
            head: document.getElementById('camera-head'),
            head_depth: document.getElementById('camera-head-depth'),
            hand_left: document.getElementById('camera-hand-left'),
            hand_right: document.getElementById('camera-hand-right'),
            hand_left_depth: document.getElementById('camera-hand-left-depth'),
            hand_right_depth: document.getElementById('camera-hand-right-depth'),
            head_left_fisheye: document.getElementById('camera-head-left-fisheye'),
            head_right_fisheye: document.getElementById('camera-head-right-fisheye'),
            head_stereo_right: document.getElementById('camera-head-stereo-right'),
            head_stereo_left: document.getElementById('camera-head-stereo-left'),
            head_back_fisheye: document.getElementById('camera-head-back-fisheye'),
            hand_left_upper_color: document.getElementById('camera-hand-left-upper-color'),
            hand_left_lower_color: document.getElementById('camera-hand-left-lower-color'),
            hand_right_upper_color: document.getElementById('camera-hand-right-upper-color'),
            hand_right_lower_color: document.getElementById('camera-hand-right-lower-color')
        };
    }

    /**
     * 初始化事件监听器
     */
    initEventListeners() {
        // 模式切换
        this.modeButtons.forEach(btn => {
            btn.addEventListener('click', () => {
                const mode = btn.dataset.mode;
                this.switchMode(mode);
            });
        });

        // 控制按钮
        this.startBtn.addEventListener('click', () => this.handleStart());
        this.resetBtn.addEventListener('click', () => this.handleReset());
        this.stopBtn.addEventListener('click', () => this.handleStop());
        
        // 底盘控制按钮
        this.chassisEnableBtn.addEventListener('click', () => this.handleSetChassis(true));
        this.chassisDisableBtn.addEventListener('click', () => this.handleSetChassis(false));
        
        // 相机控制
        this.cameraSelect.addEventListener('change', (e) => {
            this.selectedCamera = e.target.value;
            if (this.cameraEnabled && this.selectedCamera) {
                this.startCameraStream();
            }
        });
        
        this.toggleCameraBtn.addEventListener('click', () => this.toggleCamera());
        
        // 配置管理
        this.toggleConfigBtn.addEventListener('click', () => this.toggleConfigPanel());
        this.loadConfigBtn.addEventListener('click', () => this.loadConfig());
        this.saveConfigBtn.addEventListener('click', () => this.saveConfig());
        this.saveAndReloadBtn.addEventListener('click', () => this.saveAndReloadConfig());
        
        // 技能列表管理
        this.addSkillBtn.addEventListener('click', () => this.addSkill());
        
        // 版本信息
        this.versionBtn.addEventListener('click', () => this.showVersionInfo());
        this.closeVersionModal.addEventListener('click', () => this.hideVersionInfo());
        
        // 点击模态框外部关闭
        this.versionModal.addEventListener('click', (e) => {
            if (e.target === this.versionModal) {
                this.hideVersionInfo();
            }
        });
    }
    
    /**
     * 切换相机显示
     */
    toggleCamera() {
        if (this.cameraEnabled) {
            this.stopCameraStream();
        } else {
            if (!this.selectedCamera) {
                this.addLog('请先选择相机', 'warning');
                return;
            }
            this.startCameraStream();
        }
    }
    
    /**
     * 启动相机流
     */
    startCameraStream() {
        if (!this.selectedCamera) return;
        
        this.cameraEnabled = true;
        this.toggleCameraBtn.textContent = '隐藏相机';
        this.cameraInfo.style.display = 'flex';
        this.cameraRefreshRateEl.textContent = this.cameraRefreshRate;
        
        // 立即获取一次
        this.updateCameraImage();
        
        // 定时刷新
        this.cameraIntervalId = setInterval(() => {
            this.updateCameraImage();
        }, this.cameraRefreshRate);
        
        this.addLog(`显示相机: ${this.selectedCamera}`, 'info');
    }
    
    /**
     * 停止相机流
     */
    stopCameraStream() {
        this.cameraEnabled = false;
        this.toggleCameraBtn.textContent = '显示相机';
        
        // 停止定时器
        if (this.cameraIntervalId) {
            clearInterval(this.cameraIntervalId);
            this.cameraIntervalId = null;
        }
        
        // 取消进行中的请求
        if (this.cameraAbortController) {
            this.cameraAbortController.abort();
            this.cameraAbortController = null;
        }
        
        // 隐藏图像和信息
        this.cameraImage.style.display = 'none';
        this.cameraInfo.style.display = 'none';
        
        // 显示占位符
        const placeholder = this.cameraContainer.querySelector('.camera-placeholder');
        if (placeholder) {
            placeholder.style.display = 'flex';
        }
        
        // 释放图像 URL
        if (this.cameraImage.src) {
            URL.revokeObjectURL(this.cameraImage.src);
            this.cameraImage.src = '';
        }
        
        this.addLog('相机已隐藏', 'info');
    }
    
    /**
     * 更新相机图像
     */
    async updateCameraImage() {
        // 检查是否已启用相机
        if (!this.cameraEnabled || !this.selectedCamera) return;
        
        try {
            // 创建新的 AbortController
            this.cameraAbortController = new AbortController();
            
            const url = `${api.baseURL}/system/camera/${this.selectedCamera}`;
            const response = await fetch(url, {
                signal: this.cameraAbortController.signal
            });
            
            if (response.ok) {
                const blob = await response.blob();
                
                // 再次检查相机是否仍然启用（异步请求期间可能被停止）
                if (!this.cameraEnabled) {
                    // 相机已停止，不更新 UI，blob 会被自动回收
                    return;
                }
                
                const imageUrl = URL.createObjectURL(blob);
                
                // 释放旧的 URL
                if (this.cameraImage.src) {
                    URL.revokeObjectURL(this.cameraImage.src);
                }
                
                this.cameraImage.src = imageUrl;
                this.cameraImage.style.display = 'block';
                
                // 隐藏占位符
                const placeholder = this.cameraContainer.querySelector('.camera-placeholder');
                if (placeholder) {
                    placeholder.style.display = 'none';
                }
                
                // 更新时间
                this.cameraLastUpdateEl.textContent = this.getTimestamp();
            } else {
                const error = await response.json();
                this.addLog(`获取相机图像失败: ${error.error || response.statusText}`, 'error');
                this.stopCameraStream();
            }
            
            // 请求完成，清除 AbortController
            this.cameraAbortController = null;
        } catch (error) {
            // 请求被取消或失败
            if (error.name === 'AbortError') {
                console.log('相机请求已取消');
            } else {
                console.error('获取相机图像失败:', error);
                // 不在这里停止，避免网络波动导致停止
            }
            this.cameraAbortController = null;
        }
    }

    /**
     * 开始自动刷新状态
     */
    startAutoRefresh() {
        this.refreshStatus();
        this.loadVersionInfo(); // 加载版本信息
        this.intervalId = setInterval(() => {
            this.refreshStatus();
        }, this.refreshInterval);
    }
    
    /**
     * 加载版本信息到页脚
     */
    async loadVersionInfo() {
        try {
            const response = await api.getVersion();
            if (response.success && response.data) {
                const version = response.data.corobot_version || 'unknown';
                this.footerVersion.textContent = `CoRobot v${version}`;
            }
        } catch (error) {
            console.error('加载版本信息失败:', error);
        }
    }
    
    /**
     * 显示版本信息模态框
     */
    async showVersionInfo() {
        try {
            const response = await api.getVersion();
            
            if (response.success && response.data) {
                const data = response.data;
                
                // 填充版本信息
                document.getElementById('version-corobot').textContent = data.corobot_version || '-';
                document.getElementById('version-protocol').textContent = data.protocol_version || '-';
                document.getElementById('version-gdk').textContent = data.gdk_version || '-';
                document.getElementById('version-client-cpp-required').textContent = data.client_cpp_required_version || '-';
                document.getElementById('version-build-time').textContent = data.build_time || '-';
                document.getElementById('version-git-branch').textContent = data.git_branch || '-';
                document.getElementById('version-git-commit').textContent = data.git_commit || '-';
                
                // 显示模态框
                this.versionModal.style.display = 'flex';
            } else {
                this.addLog('获取版本信息失败: ' + (response.error || '未知错误'), 'error');
            }
        } catch (error) {
            console.error('显示版本信息失败:', error);
            this.addLog('显示版本信息失败', 'error');
        }
    }
    
    /**
     * 隐藏版本信息模态框
     */
    hideVersionInfo() {
        this.versionModal.style.display = 'none';
    }

    /**
     * 刷新系统状态
     */
    async refreshStatus() {
        try {
            const response = await api.getStatus();
            
            if (response.success) {
                this.isConnected = true;
                this.updateConnectionStatus(true);
                this.updateStatus(response.data);
            } else {
                this.addLog('获取状态失败: ' + response.error, 'error');
            }
        } catch (error) {
            this.isConnected = false;
            this.updateConnectionStatus(false);
            console.error('刷新状态失败:', error);
        }
    }

    /**
     * 更新连接状态显示
     */
    updateConnectionStatus(connected) {
        if (connected) {
            this.statusDot.className = 'status-dot online';
            this.statusText.textContent = '已连接';
        } else {
            this.statusDot.className = 'status-dot offline';
            this.statusText.textContent = '连接断开';
        }
    }

    /**
     * 更新状态显示
     */
    updateStatus(data) {
        // 应用状态
        this.appStatusEl.textContent = this.translateStatus(data.app_status);
        this.appStatusEl.style.color = this.getStatusColor(data.app_status);
        
        // 当前模式
        this.currentModeEl.textContent = this.translateMode(data.current_mode);
        this.currentMode = data.current_mode;
        
        // 更新模式按钮状态
        this.updateModeButtons(data.current_mode);
        
        // 实例状态
        const isRunning = data.instance_running;
        this.instanceRunningEl.textContent = isRunning ? '运行中 🟢' : '已停止 🔴';
        this.instanceRunningEl.style.color = isRunning ? '#4CAF50' : '#f44336';
        
        // 配置文件
        this.currentConfigEl.textContent = data.current_config || '-';
        
        // 错误信息
        if (data.last_error && data.last_error !== '') {
            this.lastErrorContainer.style.display = 'block';
            this.lastErrorEl.textContent = data.last_error;
        } else {
            this.lastErrorContainer.style.display = 'none';
        }
        
        // 更新按钮状态
        this.updateButtonStates(data);
    }

    /**
     * 更新模式按钮的激活状态
     */
    updateModeButtons(currentMode) {
        this.modeButtons.forEach(btn => {
            if (btn.dataset.mode === currentMode) {
                btn.classList.add('active');
            } else {
                btn.classList.remove('active');
            }
        });
    }

    /**
     * 更新按钮状态（启用/禁用）
     */
    updateButtonStates(data) {
        const isRunning = data.instance_running;
        const appStatus = data.app_status;
        
        // 启动按钮：只要未运行且不在加载中，就可以启动
        // 即使在 error 状态也允许尝试启动
        this.startBtn.disabled = isRunning || (appStatus === 'loading');
        
        // 停止按钮：只有在运行时可用
        this.stopBtn.disabled = !isRunning;
        
        // 重置按钮：只有在 service_policy_task 模式且未运行时可用
        this.resetBtn.disabled = (data.current_mode !== 'service_policy_task' || isRunning);
        
        // Atomic Skills 模式下隐藏 start/stop/reset 按钮（由行为树控制）
        if (data.current_mode === 'atomic_skills') {
            this.startBtn.style.display = 'none';
            this.stopBtn.style.display = 'none';
            this.resetBtn.style.display = 'none';
        } else {
            this.startBtn.style.display = '';
            this.stopBtn.style.display = '';
            this.resetBtn.style.display = '';
        }
    }

    /**
     * 切换模式
     */
    async switchMode(mode) {
        if (mode === this.currentMode) {
            this.addLog(`已经处于 ${this.translateMode(mode)} 模式`, 'info');
            return;
        }

        this.addLog(`正在切换到 ${this.translateMode(mode)} 模式...`, 'info');
        
        try {
            const response = await api.configure(mode);
            
            if (response.success) {
                this.currentMode = mode;
                this.addLog(`成功切换到 ${this.translateMode(mode)} 模式`, 'success');
                this.refreshStatus();
            } else {
                this.addLog(`切换模式失败: ${response.error}`, 'error');
            }
        } catch (error) {
            this.addLog(`切换模式失败: ${error.message}`, 'error');
        }
    }

    /**
     * 处理启动按钮点击
     */
    async handleStart() {
        this.addLog('正在启动实例...', 'info');
        this.startBtn.disabled = true;
        
        try {
            const response = await api.start();
            
            if (response.success) {
                this.addLog('实例启动成功', 'success');
            } else {
                this.addLog(`启动失败: ${response.error}`, 'error');
            }
            
            // 立即刷新状态
            setTimeout(() => this.refreshStatus(), 500);
        } catch (error) {
            this.addLog(`启动失败: ${error.message}`, 'error');
        } finally {
            setTimeout(() => {
                this.startBtn.disabled = false;
            }, 1000);
        }
    }

    /**
     * 处理重置按钮点击
     */
    async handleReset() {
        this.addLog('正在重置实例...', 'info');
        this.resetBtn.disabled = true;
        
        try {
            const response = await api.reset();
            
            if (response.success) {
                this.addLog('实例重置成功', 'success');
            } else {
                this.addLog(`重置失败: ${response.error}`, 'error');
            }
            
            setTimeout(() => this.refreshStatus(), 500);
        } catch (error) {
            this.addLog(`重置失败: ${error.message}`, 'error');
        } finally {
            setTimeout(() => {
                this.resetBtn.disabled = false;
            }, 1000);
        }
    }

    /**
     * 处理停止按钮点击
     */
    async handleStop() {
        this.addLog('正在停止实例...', 'info');
        this.stopBtn.disabled = true;
        
        try {
            const response = await api.stop();
            
            if (response.success) {
                this.addLog('实例停止成功', 'success');
            } else {
                this.addLog(`停止失败: ${response.error}`, 'error');
            }
            
            setTimeout(() => this.refreshStatus(), 500);
        } catch (error) {
            this.addLog(`停止失败: ${error.message}`, 'error');
        } finally {
            setTimeout(() => {
                this.stopBtn.disabled = false;
            }, 1000);
        }
    }

    /**
     * 处理底盘模式切换（统一接口）
     * @param {boolean} enable - true 进入底盘模式，false 退出底盘模式
     */
    async handleSetChassis(enable) {
        const action = enable ? '进入' : '退出';
        this.addLog(`正在${action}底盘模式...`, 'info');
        this.chassisEnableBtn.disabled = true;
        this.chassisDisableBtn.disabled = true;
        
        try {
            const response = await api.setChassis(enable);
            
            if (response.success) {
                this.addLog(`✅ 成功${action}底盘模式`, 'success');
            } else {
                this.addLog(`❌ ${action}底盘模式失败: ${response.error}`, 'error');
            }
        } catch (error) {
            this.addLog(`❌ ${action}底盘模式失败: ${error.message}`, 'error');
        } finally {
            setTimeout(() => {
                this.chassisEnableBtn.disabled = false;
                this.chassisDisableBtn.disabled = false;
            }, 1000);
        }
    }

    /**
     * 添加日志
     */
    addLog(message, type = 'info') {
        const logEntry = document.createElement('div');
        logEntry.className = `log-entry log-${type}`;
        logEntry.setAttribute('data-time', this.getTimestamp());
        logEntry.textContent = message;
        
        this.logContainer.appendChild(logEntry);
        
        // 保持最多 100 条日志
        while (this.logContainer.children.length > 100) {
            this.logContainer.removeChild(this.logContainer.firstChild);
        }
        
        // 滚动到底部
        this.logContainer.scrollTop = this.logContainer.scrollHeight;
    }

    /**
     * 获取当前时间戳
     */
    getTimestamp() {
        const now = new Date();
        return now.toLocaleTimeString('zh-CN', { hour12: false });
    }

    /**
     * 翻译状态文本
     */
    translateStatus(status) {
        const statusMap = {
            'idle': '空闲',
            'loading': '加载中',
            'running': '运行中',
            'error': '错误'
        };
        return statusMap[status] || status;
    }

    /**
     * 获取状态颜色
     */
    getStatusColor(status) {
        const colorMap = {
            'idle': '#2196F3',
            'loading': '#ff9800',
            'running': '#4CAF50',
            'error': '#f44336'
        };
        return colorMap[status] || '#333333';
    }

    /**
     * 翻译模式文本
     */
    translateMode(mode) {
        const modeMap = {
            'remote_env': 'Remote Env',
            'service_policy_task': 'Service Policy Task',
            'atomic_skills': 'Atomic Skills'
        };
        return modeMap[mode] || mode;
    }
    
    /**
     * 切换配置面板显示
     */
    toggleConfigPanel() {
        if (this.configPanel.style.display === 'none') {
            this.configPanel.style.display = 'block';
            this.toggleConfigBtn.textContent = '收起配置';
            // 加载当前配置
            this.loadConfig();
        } else {
            this.configPanel.style.display = 'none';
            this.toggleConfigBtn.textContent = '展开配置';
        }
    }
    
    /**
     * 加载配置
     */
    async loadConfig() {
        try {
            const response = await api.getConfig();
            
            if (response.success) {
                const config = response.data;
                
                // 填充 Remote Env 配置
                if (config.remote_env) {
                    if (config.remote_env.communication) {
                        this.remoteEnvHost.value = config.remote_env.communication.host || '';
                        this.remoteEnvPort.value = config.remote_env.communication.port || '';
                    }
                }
                
                // 填充 Service Policy Task 配置
                if (config.service_policy_task) {
                    if (config.service_policy_task.policy) {
                        this.policyHost.value = config.service_policy_task.policy.host || '';
                        this.policyPort.value = config.service_policy_task.policy.port || '';
                    }
                    if (config.service_policy_task.task) {
                        this.taskPrompt.value = config.service_policy_task.task.prompt || '';
                        this.taskStepInterval.value = config.service_policy_task.task.step_interval || 1.0;
                        this.taskMaxSteps.value = config.service_policy_task.task.max_steps || 0;
                    }
                }
                
                // 填充 Atomic Skills 配置
                if (config.atomic_skills) {
                    // 加载技能列表
                    if (config.atomic_skills.skills && Array.isArray(config.atomic_skills.skills)) {
                        this.skills = config.atomic_skills.skills;
                        this.renderSkillsList();
                    }
                }
                
                // 填充相机配置（根据当前模式选择相应的相机配置）
                let currentModeConfig = null;
                if (config.current_mode === 'remote_env') {
                    currentModeConfig = config.remote_env;
                } else if (config.current_mode === 'service_policy_task') {
                    currentModeConfig = config.service_policy_task;
                } else if (config.current_mode === 'atomic_skills') {
                    currentModeConfig = config.atomic_skills;
                }
                    
                if (currentModeConfig && currentModeConfig.enabled_streams && 
                    currentModeConfig.enabled_streams.camera) {
                    const cameras = currentModeConfig.enabled_streams.camera;
                    for (const [key, checkbox] of Object.entries(this.cameraCheckboxes)) {
                        if (checkbox) {
                            checkbox.checked = cameras[key] || false;
                        }
                    }
                }
                
                this.addLog('所有模式的配置加载成功', 'info');
            } else {
                this.addLog(`加载配置失败: ${response.error}`, 'error');
            }
        } catch (error) {
            console.error('加载配置失败:', error);
            this.addLog('加载配置失败', 'error');
        }
    }
    
    /**
     * 保存配置
     */
    async saveConfig() {
        try {
            // 构造配置对象（保存所有模式的配置）
            const config = {};
            
            // Remote Env 配置
            config.remote_env = {
                communication: {
                    host: this.remoteEnvHost.value,
                    port: parseInt(this.remoteEnvPort.value) || 8891
                },
                enabled_streams: {
                    camera: {}
                }
            };
            
            // Service Policy Task 配置
            config.service_policy_task = {
                policy: {
                    host: this.policyHost.value,
                    port: parseInt(this.policyPort.value) || 8000
                },
                task: {
                    prompt: this.taskPrompt.value,
                    step_interval: parseFloat(this.taskStepInterval.value) || 1.0,
                    max_steps: parseInt(this.taskMaxSteps.value) || 0
                },
                enabled_streams: {
                    camera: {}
                }
            };
            
            // Atomic Skills 配置（只保存相机配置，技能列表在 YAML 文件中手动编辑）
            config.atomic_skills = {
                skills: this.skills,  // 保存技能列表
                enabled_streams: {
                    camera: {}
                }
            };
            
            // 相机配置（所有模式使用相同的相机配置）
            for (const [key, checkbox] of Object.entries(this.cameraCheckboxes)) {
                if (checkbox) {
                    config.remote_env.enabled_streams.camera[key] = checkbox.checked;
                    config.service_policy_task.enabled_streams.camera[key] = checkbox.checked;
                    config.atomic_skills.enabled_streams.camera[key] = checkbox.checked;
                }
            }
            
            const response = await api.saveConfig(config);
            
            if (response.success) {
                this.addLog('所有模式的配置保存成功！', 'success');
                if (response.data && response.data.saved_files) {
                    this.addLog(`已保存: ${response.data.saved_files.join(', ')}`, 'info');
                }
            } else {
                this.addLog(`保存配置失败: ${response.error}`, 'error');
            }
        } catch (error) {
            console.error('保存配置失败:', error);
            this.addLog('保存配置失败', 'error');
        }
    }
    
    /**
     * 保存配置并重新初始化实例
     */
    async saveAndReloadConfig() {
        try {
            // 构造配置对象（保存所有模式的配置）
            const config = {};
            
            // Remote Env 配置
            config.remote_env = {
                communication: {
                    host: this.remoteEnvHost.value,
                    port: parseInt(this.remoteEnvPort.value) || 8766
                },
                enabled_streams: {
                    camera: {}
                }
            };
            
            // Service Policy Task 配置
            config.service_policy_task = {
                policy: {
                    host: this.policyHost.value,
                    port: parseInt(this.policyPort.value) || 8000
                },
                task: {
                    prompt: this.taskPrompt.value,
                    step_interval: parseFloat(this.taskStepInterval.value) || 1.0,
                    max_steps: parseInt(this.taskMaxSteps.value) || 0
                },
                enabled_streams: {
                    camera: {}
                }
            };
            
            // Atomic Skills 配置（只保存相机配置）
            config.atomic_skills = {
                skills: this.skills,  // 保存技能列表
                enabled_streams: {
                    camera: {}
                }
            };
            
            // 相机配置（所有模式使用相同的相机配置）
            for (const [key, checkbox] of Object.entries(this.cameraCheckboxes)) {
                if (checkbox) {
                    config.remote_env.enabled_streams.camera[key] = checkbox.checked;
                    config.service_policy_task.enabled_streams.camera[key] = checkbox.checked;
                    config.atomic_skills.enabled_streams.camera[key] = checkbox.checked;
                }
            }
            
            // 保存配置
            const saveResponse = await api.saveConfig(config);
            
            if (!saveResponse.success) {
                this.addLog(`保存配置失败: ${saveResponse.error}`, 'error');
                return;
            }
            
            this.addLog('配置保存成功！开始重新初始化后端实例...', 'success');
            
            // 等待 500ms 让配置完全写入
            await new Promise(resolve => setTimeout(resolve, 500));
            
            // 停止当前实例
            const modeNames = {
                'remote_env': 'RemoteEnv',
                'service_policy_task': 'ServicePolicyTask',
                'atomic_skills': 'AtomicSkills'
            };
            const modeName = modeNames[this.currentMode] || this.currentMode;
            this.addLog(`停止 ${modeName} 实例...`, 'info');
            const stopResponse = await api.stop();
            
            if (!stopResponse.success) {
                this.addLog(`停止实例失败: ${stopResponse.error}`, 'error');
                return;
            }
            
            // 等待 1 秒让实例完全停止和清理
            await new Promise(resolve => setTimeout(resolve, 1000));
            
            // 重新切换到当前模式（触发重新创建和初始化实例）
            this.addLog(`重新创建并初始化 ${modeName} 实例（加载新配置）...`, 'info');
            const configResponse = await api.configure(this.currentMode);
            
            if (configResponse.success) {
                this.addLog(`${modeName} 实例重新初始化成功！新配置已生效`, 'success');
                // 刷新状态
                await this.refreshStatus();
            } else {
                this.addLog(`重新初始化失败: ${configResponse.error}`, 'error');
            }
            
        } catch (error) {
            console.error('保存并重新初始化失败:', error);
            this.addLog('保存并重新初始化失败', 'error');
        }
    }
    
    /**
     * 添加新技能
     */
    addSkill() {
        const newSkill = {
            skill_name: `skill_${this.skills.length + 1}`,
            host: '127.0.0.1',
            port: 8763 + this.skills.length,
            state_publish_frequency: 10.0,
            step_interval: 1  // 默认 1s
        };
        this.skills.push(newSkill);
        this.renderSkillsList();
        this.addLog('添加新技能节点', 'info');
    }
    
    /**
     * 删除技能
     */
    removeSkill(index) {
        if (confirm(`确定要删除技能 "${this.skills[index].skill_name}" 吗？`)) {
            this.skills.splice(index, 1);
            this.renderSkillsList();
            this.addLog('删除技能节点', 'info');
        }
    }
    
    /**
     * 渲染技能列表
     */
    renderSkillsList() {
        this.skillsList.innerHTML = '';
        
        if (this.skills.length === 0) {
            this.skillsList.innerHTML = '<p style="text-align: center; color: #999; padding: 20px;">暂无技能节点，点击"+ 添加技能"按钮添加</p>';
            return;
        }
        
        this.skills.forEach((skill, index) => {
            const skillItem = document.createElement('div');
            skillItem.className = 'skill-item';
            skillItem.innerHTML = `
                <div class="skill-item-header">
                    <div class="skill-item-title">技能 #${index + 1}: ${skill.skill_name}</div>
                    <button class="skill-item-remove" onclick="app.removeSkill(${index})">🗑️ 删除</button>
                </div>
                <div class="skill-item-fields">
                    <div class="form-group">
                        <label>技能名称:</label>
                        <input type="text" value="${skill.skill_name}" 
                               placeholder="例如: pick_rl_left"
                               onchange="app.updateSkill(${index}, 'skill_name', this.value)">
                    </div>
                    <div class="form-group">
                        <label>端口:</label>
                        <input type="number" value="${skill.port}" 
                               placeholder="8763"
                               onchange="app.updateSkill(${index}, 'port', parseInt(this.value))">
                    </div>
                    <div class="form-group">
                        <label>服务器地址:</label>
                        <input type="text" value="${skill.host}" 
                               placeholder="127.0.0.1"
                               onchange="app.updateSkill(${index}, 'host', this.value)">
                    </div>
                    <div class="form-group">
                        <label>RPC 调用间隔 (秒):</label>
                        <input type="number" step="1" value="${skill.step_interval}" 
                               placeholder="0.05"
                               onchange="app.updateSkill(${index}, 'step_interval', parseFloat(this.value))">
                    </div>
                    <div class="form-group">
                        <label>状态上报频率 (Hz, 0=立即):</label>
                        <input type="number" step="0.1" value="${skill.state_publish_frequency}" 
                               placeholder="10.0"
                               onchange="app.updateSkill(${index}, 'state_publish_frequency', parseFloat(this.value))">
                    </div>
                </div>
            `;
            this.skillsList.appendChild(skillItem);
        });
    }
    
    /**
     * 更新技能字段
     */
    updateSkill(index, field, value) {
        this.skills[index][field] = value;
        // 如果更新的是 skill_name，重新渲染标题
        if (field === 'skill_name') {
            this.renderSkillsList();
        }
        this.addLog(`更新技能 #${index + 1} 的 ${field}`, 'info');
    }
}

// 页面加载完成后初始化应用
document.addEventListener('DOMContentLoaded', () => {
    window.app = new CoRobotApp();
    console.log('CoRobot 控制面板已初始化');
});

