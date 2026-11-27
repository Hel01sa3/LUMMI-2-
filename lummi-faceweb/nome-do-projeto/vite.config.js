import { defineConfig } from 'vite'
import react from '@vitejs/plugin-react'

export default defineConfig({
  plugins: [react()],
  server: {
    // Permite acessar o servidor de desenvolvimento pela rede local, se necessario.
    host: '0.0.0.0',
    proxy: {
      '/api': {
        target: 'http://192.168.4.1',
        changeOrigin: true,
      },
    },
  },
})
