import Native from 'liblibrary.so'
import { matrix4 } from '@kit.ArkUI';

export const FGIdentityMatrix4 = matrix4.init([
  1, 0, 0, 0,
  0, 1, 0, 0,
  0, 0, 1, 0,
  0, 0, 0, 1]);

export { Native }

export { MainPage } from './src/main/ets/components/MainPage';