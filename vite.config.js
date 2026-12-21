import { defineConfig } from 'vite';
import react from '@vitejs/plugin-react';
import path from 'node:path';
export default defineConfig({root:path.resolve('frontend'),plugins:[react()],server:{host:'0.0.0.0',port:5173,strictPort:true,proxy:{'/api':'http://localhost:5000'}},build:{outDir:'../dist',emptyOutDir:true}});
