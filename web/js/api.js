/**
 * API 封装模块
 * 封装所有与后端 HTTP API 的交互
 */

class CoRobotAPI {
    constructor(baseURL = '') {
        // 如果在 Docker 中，使用相对路径即可
        // 因为前端和后端在同一个服务器上
        this.baseURL = baseURL || window.location.origin;
    }

    /**
     * 发送 HTTP 请求的通用方法
     */
    async request(endpoint, options = {}) {
        const url = `${this.baseURL}${endpoint}`;
        
        const defaultOptions = {
            method: 'GET',
            headers: {
                'Content-Type': 'application/json',
            },
        };

        const mergedOptions = { ...defaultOptions, ...options };

        try {
            const response = await fetch(url, mergedOptions);
            const data = await response.json();
            return data;
        } catch (error) {
            console.error('API 请求失败:', error);
            throw error;
        }
    }

    /**
     * 获取系统状态
     * GET /system/status
     */
    async getStatus() {
        return await this.request('/system/status');
    }

    /**
     * 启动任务
     * POST /system/start
     */
    async start() {
        return await this.request('/system/start', {
            method: 'POST',
        });
    }

    /**
     * 停止任务
     * POST /system/stop
     */
    async stop() {
        return await this.request('/system/stop', {
            method: 'POST',
        });
    }

    /**
     * 重置任务
     * POST /system/reset
     */
    async reset() {
        return await this.request('/system/reset', {
            method: 'POST',
        });
    }

    /**
     * 切换配置/模式
     * POST /system/configure
     * @param {string} mode - 'remote_env', 'service_policy_task', 或 'atomic_skills'
     */
    async configure(mode) {
        return await this.request('/system/configure', {
            method: 'POST',
            body: JSON.stringify({ mode }),
        });
    }
    
    /**
     * 获取当前模式的配置
     * GET /system/config
     */
    async getConfig() {
        return await this.request('/system/config');
    }
    
    /**
     * 保存配置
     * POST /system/config
     * @param {object} config - 配置对象
     */
    async saveConfig(config) {
        return await this.request('/system/config', {
            method: 'POST',
            body: JSON.stringify(config),
        });
    }
    
    /**
     * 设置底盘模式（统一接口）
     * POST /system/chassis
     * @param {boolean} enable - true 进入底盘模式，false 退出底盘模式
     */
    async setChassis(enable) {
        return await this.request('/system/chassis', {
            method: 'POST',
            body: JSON.stringify({ enable }),
        });
    }
    
    /**
     * 获取版本信息
     * GET /system/version
     */
    async getVersion() {
        return await this.request('/system/version');
    }
}

// 导出 API 实例
const api = new CoRobotAPI();

