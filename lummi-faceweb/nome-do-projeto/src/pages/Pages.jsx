import { useEffect, useState } from 'react'
import Mascot from '../components/Mascot.jsx'
import {
  getDeviceConfig,
  getDeviceStatus,
  isDemoMode,
  sendFocusConfig,
} from '../services/deviceService.js'

export function Welcome({ onStart, lummi }) {
  return (
    <main className="welcome-screen">
      <div className="welcome-decor" aria-hidden="true">
        <span className="sparkle sparkle--one">✦</span>
        <span className="sparkle sparkle--two">✿</span>
        <span className="sparkle sparkle--three">♡</span>
        <span className="sparkle sparkle--four">✦</span>
      </div>
      <div className="welcome-mascot">
        <Mascot size="welcome" expression={lummi?.expression || 'happy'} animation="entering" booting />
      </div>
      <div className="welcome-copy">
        <p className="welcome-kicker">O seu companheiro chegou</p>
        <h1>Oooi! Que bom ter você aqui! <span aria-hidden="true">♡</span></h1>
        <p>Eu sou o LUMMI e vou te acompanhar nessa jornada.</p>
      </div>
      <button className="primary-button welcome-button" type="button" onClick={onStart}>
        Vamos começar
        <span aria-hidden="true">→</span>
      </button>
    </main>
  )
}

function FeatureIcon({ type }) {
  const icons = {
    focus: <path d="M12 7a5 5 0 1 0 5 5M12 2v3M12 19v3M2 12h3M19 12h3" />,
    simon: <><circle cx="8" cy="8" r="3"/><circle cx="16" cy="8" r="3"/><circle cx="8" cy="16" r="3"/><circle cx="16" cy="16" r="3"/></>,
    device: <><rect x="6" y="3" width="12" height="18" rx="4"/><path d="M10 17h4"/></>,
    help: <><circle cx="12" cy="12" r="9"/><path d="M9.8 9a2.4 2.4 0 1 1 3.6 2.1c-.9.5-1.4 1.1-1.4 2.2M12 16.8h.01"/></>,
  }
  return (
    <svg viewBox="0 0 24 24" aria-hidden="true" className="feature-icon">
      <g fill="none" stroke="currentColor" strokeWidth="1.8" strokeLinecap="round" strokeLinejoin="round">{icons[type]}</g>
    </svg>
  )
}

export function Home({ navigate, lummi }) {
  const features = [
    { id: 'focus', title: 'Modo Foco', copy: 'Organize seu tempo e suas pausas.', tone: 'pink' },
    { id: 'simon', title: 'Simon Says', copy: 'Treine a memória com um desafio divertido.', tone: 'lavender' },
    { id: 'device', title: 'Meu LUMMI', copy: 'Veja as informações do seu assistente.', tone: 'cream' },
    { id: 'help', title: 'Ajuda', copy: 'Descubra como aproveitar cada recurso.', tone: 'yellow' },
  ]

  return (
    <main className="page home-page">
      <section className="home-hero">
        <div className="home-hero-copy">
          <p className="eyebrow">Uma pausa boa começa aqui</p>
          <h1>Oi! Como posso te ajudar hoje?</h1>
          <div className="connection-pill">
            <span className={isDemoMode ? 'status-dot status-dot--demo' : 'status-dot'} />
            {isDemoMode ? 'Modo demonstração' : 'Verificando o LUMMI'}
          </div>
        </div>
        <Mascot size="medium" expression={lummi?.expression || 'happy'} animation={lummi?.animation || 'idle'} />
      </section>
      <section className="feature-grid" aria-label="Recursos do LUMMI">
        {features.map((feature) => (
          <button
            className={`feature-card feature-card--${feature.tone}`}
            type="button"
            key={feature.id}
            onClick={() => navigate(feature.id)}
          >
            <span className="feature-card-icon"><FeatureIcon type={feature.id} /></span>
            <span className="feature-card-copy">
              <strong>{feature.title}</strong>
              <small>{feature.copy}</small>
            </span>
            <span className="feature-arrow" aria-hidden="true">→</span>
          </button>
        ))}
      </section>
    </main>
  )
}

function TimeControl({ label, hint, value, min, max, step = 1, onChange }) {
  return (
    <div className="time-control">
      <div className="time-control-heading">
        <div>
          <strong>{label}</strong>
          <small>{hint}</small>
        </div>
        <div className="time-value"><b>{value}</b><span>min</span></div>
      </div>
      <input
        aria-label={label}
        type="range"
        min={min}
        max={max}
        step={step}
        value={value}
        onChange={(event) => onChange(Number(event.target.value))}
      />
      <div className="range-limits"><span>{min} min</span><span>{max} min</span></div>
    </div>
  )
}

export function Focus({ lummi }) {
  const [focus, setFocus] = useState(25)
  const [breakTime, setBreakTime] = useState(5)
  const [feedback, setFeedback] = useState(null)
  const [sending, setSending] = useState(false)

  useEffect(() => {
    if (!isDemoMode) getDeviceConfig().then((config) => {
      if (Number.isInteger(config.focusMinutes)) setFocus(config.focusMinutes)
      if (Number.isInteger(config.breakMinutes)) setBreakTime(config.breakMinutes)
    }).catch(() => setFeedback({ type: 'error', text: 'Não foi possível carregar as configurações atuais.' }))
  }, [])

  async function handleSubmit() {
    setSending(true)
    setFeedback(null)
    try {
      const result = await sendFocusConfig(focus, breakTime)
      if (result.demo) {
        lummi?.setExpression('curious')
        setFeedback({ type: 'demo', text: result.message })
      } else {
        lummi?.setExpression('happy')
        lummi?.celebrate()
        setFeedback({ type: 'success', text: 'Configuração enviada e confirmada pelo LUMMI.' })
      }
    } catch (error) {
      setFeedback({ type: 'error', text: error.message })
    } finally {
      setSending(false)
    }
  }

  return (
    <main className="page form-page">
      <section className="page-heading">
        <div>
          <p className="eyebrow">Modo Foco</p>
          <h1>Vamos organizar seu foco?</h1>
        </div>
        <Mascot size="small" expression="focused" animation={lummi?.animation || 'idle'} />
      </section>
      {isDemoMode && <div className="demo-banner">Modo demonstração — nenhuma configuração será enviada ao ESP32.</div>}
      <section className="time-controls">
        <TimeControl label="Tempo de foco" hint="Um bloco tranquilo de concentração" value={focus} min={5} max={120} onChange={setFocus} />
        <TimeControl label="Tempo de descanso" hint="Uma pausa para recuperar as energias" value={breakTime} min={1} max={30} onChange={setBreakTime} />
      </section>
      <button className="primary-button wide-button" type="button" onClick={handleSubmit} disabled={sending}>
        {sending ? 'Enviando...' : 'Enviar para meu LUMMI'}
      </button>
      {feedback && <div className={`feedback feedback--${feedback.type}`} role="status">{feedback.text}</div>}
    </main>
  )
}

const difficulties = [
  { id: 'easy', title: 'Fácil', copy: 'Sequências menores e sinais mais demorados.', detail: 'Ritmo suave', tone: 'easy' },
  { id: 'normal', title: 'Normal', copy: 'Sequências intermediárias e ritmo equilibrado.', detail: 'Ritmo equilibrado', tone: 'normal' },
  { id: 'hard', title: 'Difícil', copy: 'Sequências maiores com intervalo menor.', detail: 'Ritmo rápido', tone: 'hard' },
]

export function SimonSays({ lummi }) {
  const [difficulty, setDifficulty] = useState('normal')
  const [feedback, setFeedback] = useState(null)

  function sendConfiguration() {
    if (isDemoMode) {
      lummi?.setExpression('excited')
      setFeedback({ type: 'demo', text: 'Modo demonstração: nenhuma configuração foi enviada ao ESP32.' })
    } else {
      lummi?.setExpression('curious')
      setFeedback({ type: 'pending', text: 'A interface aguarda o endpoint de Simon Says no firmware.' })
    }
  }

  return (
    <main className="page form-page">
      <section className="page-heading">
        <div>
          <p className="eyebrow">Simon Says</p>
          <h1>Qual desafio hoje?</h1>
        </div>
        <Mascot size="small" expression="excited" animation={lummi?.animation || 'idle'} />
      </section>
      {isDemoMode && <div className="demo-banner">Modo demonstração — o jogo continua no ESP32.</div>}
      <div className="difficulty-grid" role="radiogroup" aria-label="Dificuldade">
        {difficulties.map((item) => (
          <button
            className={`difficulty-card difficulty-card--${item.tone} ${difficulty === item.id ? 'is-selected' : ''}`}
            type="button"
            role="radio"
            aria-checked={difficulty === item.id}
            key={item.id}
            onClick={() => {
              setDifficulty(item.id)
              lummi?.setExpression(item.id === 'hard' ? 'surprised' : 'excited')
            }}
          >
            <span className="difficulty-check" aria-hidden="true">{difficulty === item.id ? '✓' : ''}</span>
            <strong>{item.title}</strong>
            <span>{item.copy}</span>
            <small>{item.detail}</small>
          </button>
        ))}
      </div>
      <button className="primary-button wide-button" type="button" onClick={sendConfiguration}>
        Enviar configuração
      </button>
      {feedback && <div className={`feedback feedback--${feedback.type}`} role="status">{feedback.text}</div>}
    </main>
  )
}

export function Device({ lummi }) {
  const [status, setStatus] = useState(null)
  const [error, setError] = useState(null)

  useEffect(() => {
    getDeviceStatus().then(setStatus).catch((reason) => setError(reason.message))
  }, [])

  const rows = status ? [
    ['Nome do dispositivo', status.name || 'LUMMI'],
    ['Rede Wi-Fi', status.network || 'Não disponível'],
    ['Endereço local', status.address || '192.168.4.1'],
    ['Estado do temporizador', status.timerState || 'Não disponível'],
  ] : []

  return (
    <main className="page form-page">
      <section className="page-heading">
        <div>
          <p className="eyebrow">Meu LUMMI</p>
          <h1>Informações do assistente</h1>
        </div>
        <Mascot size="small" expression={error ? 'sleepy' : 'curious'} animation={lummi?.animation || 'idle'} />
      </section>
      {isDemoMode && <div className="demo-banner">Modo demonstração — os dados abaixo são fictícios.</div>}
      {error && <div className="feedback feedback--error" role="status">{error}</div>}
      <section className="device-card">
        <div className="device-status">
          <span className={
            isDemoMode
              ? 'status-dot status-dot--demo'
              : status?.connected === true
                ? 'status-dot status-dot--connected'
                : 'status-dot'
          } />
          <div>
            <strong>{isDemoMode ? 'Demonstração' : status?.connected === true ? 'Conectado' : status ? 'Desconectado' : 'Conectando'}</strong>
            <small>{isDemoMode ? 'Sem conexão real' : status?.connected === true ? 'Confirmação recebida do dispositivo' : status ? 'Aguardando confirmação do dispositivo' : 'Consultando o dispositivo'}</small>
          </div>
        </div>
        {rows.map(([label, value]) => (
          <div className="device-row" key={label}><span>{label}</span><strong>{value}</strong></div>
        ))}
      </section>
    </main>
  )
}

export function Help({ lummi }) {
  const sections = [
    ['Conectar ao LUMMI', 'Conecte o celular à rede Wi-Fi criada pelo ESP32 e acesse 192.168.4.1.'],
    ['Configurar o foco', 'Escolha o tempo de concentração e descanso na tela Modo Foco. Os limites são protegidos pela interface.'],
    ['Usar o Simon Says', 'Selecione uma dificuldade e confirme no LUMMI. Os sinais continuam sendo executados pelos LEDs e botões físicos.'],
  ]
  return (
    <main className="page form-page help-page">
      <section className="page-heading">
        <div>
          <p className="eyebrow">Ajuda e informações</p>
          <h1>Vamos usar juntos</h1>
        </div>
        <Mascot size="small" expression="happy" animation={lummi?.animation || 'idle'} />
      </section>
      <section className="help-list">
        {sections.map(([title, copy], index) => (
          <article className="help-item" key={title}>
            <span>{index + 1}</span>
            <div><h2>{title}</h2><p>{copy}</p></div>
          </article>
        ))}
      </section>
    </main>
  )
}
