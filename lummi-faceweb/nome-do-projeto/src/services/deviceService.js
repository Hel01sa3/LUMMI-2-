
const isLocalDevelopment =
  window.location.hostname === 'localhost' ||
  window.location.hostname === '127.0.0.1'

// Em desenvolvimento, o Vite encaminha as chamadas para o ESP32.
const API_BASE = isLocalDevelopment ? '' : null

export const isDemoMode = API_BASE === null

async function request(path, options = {}) {
  const controller = new AbortController()
  const timeout = window.setTimeout(() => controller.abort(), 4000)

  try {
    const response = await fetch(`${API_BASE || ''}${path}`, {
      ...options,
      signal: controller.signal,
      headers: {
        'Content-Type': 'application/json',
        ...(options.headers || {}),
      },
    })

    if (!response.ok) {
      throw new Error(`Erro HTTP ${response.status}`)
    }

    return await response.json()
  } catch (error) {
    if (error.name === 'AbortError') {
      throw new Error('Tempo limite ao comunicar com o LUMMI.')
    }

    if (error.message.startsWith('Erro HTTP')) {
      throw error
    }

    throw new Error('Não foi possível comunicar com o dispositivo.')
  } finally {
    window.clearTimeout(timeout)
  }
}

export async function getDeviceStatus() {
  if (isDemoMode) {
    return {
      demo: true,
      name: 'LUMMI',
      network: 'LUMMI-WiFi',
      address: '192.168.4.1',
      timerState: 'Disponível',
      connected: false,
    }
  }

  const status = await request('/api/status')

  // Valida a estrutura esperada da resposta do firmware.
  if (
    !status ||
    typeof status !== 'object' ||
    Array.isArray(status) ||
    typeof status.state !== 'string' ||
    !status.wifi ||
    typeof status.wifi !== 'object' ||
    Array.isArray(status.wifi) ||
    typeof status.wifi.active !== 'boolean'
  ) {
    throw new Error('Resposta de status inválida.')
  }

  const states = {
    idle: 'Disponível',
    focus: 'Em foco',
    break: 'Em descanso',
    paused: 'Pausado',
  }

  return {
    ...status,
    demo: false,
    name: 'LUMMI',
    network: status.wifi.ssid || 'Não disponível',
    address: status.wifi.ip || 'Não disponível',
    timerState: states[status.state] || status.state,
    connected: status.wifi.active === true,
  }
}

export async function getDeviceConfig() {
  if (isDemoMode) {
    return { demo: true, focusMinutes: 25, breakMinutes: 5 }
  }

  const config = await request('/api/config')

  if (!config || typeof config !== 'object') {
    throw new Error('Resposta de configuração inválida.')
  }

  if (config.focusMinutes !== undefined) {
    validateFocusConfig(config.focusMinutes, config.breakMinutes ?? 5)
  }

  return config
}

export function validateFocusConfig(focusMinutes, breakMinutes) {
  if (!Number.isInteger(focusMinutes) || focusMinutes < 5 || focusMinutes > 120) {
    throw new Error('O foco deve ter entre 5 e 120 minutos.')
  }

  if (!Number.isInteger(breakMinutes) || breakMinutes < 1 || breakMinutes > 30) {
    throw new Error('O descanso deve ter entre 1 e 30 minutos.')
  }
}

export async function sendFocusConfig(focusMinutes, breakMinutes) {
  validateFocusConfig(focusMinutes, breakMinutes)

  if (isDemoMode) {
    return {
      accepted: false,
      demo: true,
      message: 'Modo demonstração: nenhum dado foi enviado ao ESP32.',
    }
  }

  return request('/api/config', {
    method: 'POST',
    body: JSON.stringify({ focusMinutes, breakMinutes }),
  })
}
